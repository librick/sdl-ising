#include <SDL.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <random>
#include <string_view>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "graph_rect.h"
#include "graph_tri.h"
#include "ising.h"
#include "node_map.h"

int main(int argc, char* argv[]) {
    const std::string_view lattice = argc > 1 ? argv[1] : "rect";
    if (lattice != "rect" && lattice != "tri") {
        std::fprintf(stderr, "usage: %s [rect|tri]\n", argv[0]);
        return 1;
    }
    const bool tri = lattice == "tri";

    const double J = 1.0;
    double h = 0.0;
    const double k = 1.0;
    // Start at the critical temperature: 2 / ln(1 + sqrt(2)) for square, 4 / ln(3) for triangular
    double temperature = tri ? 3.64 : 2.27;
    int sweeps_per_frame = 1;

    const int width = 200, height = 200, scale = 4;
    std::optional<GraphRect> rect_lattice;
    std::optional<GraphTri> tri_lattice;
    if (tri) {
        tri_lattice.emplace(width, height);
    } else {
        rect_lattice.emplace(width, height);
    }
    const Graph& graph = tri ? tri_lattice->graph() : rect_lattice->graph();

    // The texture each lattice is drawn into,
    // the window it is stretched over,
    // and the texels each node fills.
    // The triangular lattice is drawn at double horizontal resolution
    // so that each row can be shifted by half a site,
    // and its rows are sqrt(3)/2 apart.
    const int tex_width = tri ? 2 * width : width;
    const int tex_height = height;
    const int win_width = width * scale;
    const int win_height = tri ? static_cast<int>(std::lround(height * scale * std::sqrt(3.0) / 2.0)) : height * scale;
    const std::size_t texels_per_node = tri ? 2 : 1;
    // Room below the lattice for controls
    const int panel_height = 280;
    std::vector<std::size_t> node_texels;
    node_texels.reserve(graph.size() * texels_per_node);
    for (std::size_t i = 0; i < graph.size(); i++) {
        if (tri) {
            // Site (x, y) sits at x - y/2 horizontally,
            // wrapped around the periodic boundary
            const Coord c = tri_lattice->toCoord(i);
            const int px = ((2 * static_cast<int>(c.x) - static_cast<int>(c.y)) % tex_width + tex_width) % tex_width;
            node_texels.push_back(c.y * tex_width + px);
            node_texels.push_back(c.y * tex_width + (px + 1) % tex_width);
        } else {
            const Coord c = rect_lattice->toCoord(i);
            node_texels.push_back(c.y * tex_width + c.x);
        }
    }

    NodeMap spins(graph, true);
    std::mt19937 rng(std::random_device{}());
    std::bernoulli_distribution coin(0.5);
    for (std::size_t i = 0; i < graph.size(); i++) {
        spins.set(i, coin(rng));
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow(
        "Ising",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        win_width,
        win_height + panel_height,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(window, -1, 0) : nullptr;
    SDL_Texture* texture = renderer ? SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        tex_width,
        tex_height
    ) : nullptr;
    if (!texture) {
        std::fprintf(stderr, "SDL setup: %s\n", SDL_GetError());
        return 1;
    }
    std::vector<std::uint32_t> pixels(static_cast<std::size_t>(tex_width * tex_height));

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
#ifdef __EMSCRIPTEN__
    SDL_SetHint(SDL_HINT_EMSCRIPTEN_KEYBOARD_ELEMENT, "#canvas");
#endif
    ImGui::StyleColorsDark();
    // Finger-sized sliders
    ImGui::GetStyle().FramePadding.y = 12.0f;
    ImGui::GetStyle().GrabMinSize = 24.0f;
    ImGui::GetStyle().ItemSpacing.y = 8.0f;
    ImGui::GetStyle().TouchExtraPadding = ImVec2(4.0f, 4.0f);
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);
    ImGui::GetIO().Fonts->AddFontFromFileTTF("external/imgui/misc/fonts/Roboto-Medium.ttf");
#ifdef __EMSCRIPTEN__
    ImGui::GetStyle().FontSizeBase = 16.0f;
#else
    ImGui::GetStyle().FontSizeBase = 20.0f;
#endif

    bool running = true;
    auto frame = [&] {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL2_ProcessEvent(&e);
            if (e.type == SDL_QUIT) {
                running = false;
            } else if (e.type == SDL_KEYDOWN && !ImGui::GetIO().WantCaptureKeyboard) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE: running = false; break;
                }
            }
        }

        int out_width, out_height, window_height;
        SDL_GetRendererOutputSize(renderer, &out_width, &out_height);
        SDL_GetWindowSize(window, nullptr, &window_height);
        const double pixel_ratio = static_cast<double>(out_height) / window_height;
        const double fit = std::min(
            static_cast<double>(out_width) / win_width,
            (out_height - panel_height * pixel_ratio) / win_height
        );
        SDL_Rect dst;
        dst.w = static_cast<int>(win_width * fit);
        dst.h = static_cast<int>(win_height * fit);
        dst.x = (out_width - dst.w) / 2;
        dst.y = 0;

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        const ImGuiIO& io = ImGui::GetIO();
        const float panel_top = dst.h / io.DisplayFramebufferScale.y;
        ImGui::SetNextWindowPos(ImVec2(0.0f, panel_top));
        ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, io.DisplaySize.y - panel_top));
        const ImGuiWindowFlags panel_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
            | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBringToFrontOnFocus;
        if (ImGui::Begin("Ising", nullptr, panel_flags)) {
            ImGui::Text("Lattice: %s     J = %.0f", tri ? "triangular" : "square", J);
            const double t_min = 0.05, t_max = 6.0;
            ImGui::TextUnformatted("T");
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::SliderScalar("##T", ImGuiDataType_Double, &temperature, &t_min, &t_max, "%.2f", ImGuiSliderFlags_AlwaysClamp);
            ImGui::TextUnformatted("sweeps/frame");
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::SliderInt("##sweeps", &sweeps_per_frame, 0, 20, "%d", ImGuiSliderFlags_AlwaysClamp);
            const double h_min = -1.0, h_max = 1.0;
            ImGui::TextUnformatted("h");
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::SliderScalar("##h", ImGuiDataType_Double, &h, &h_min, &h_max, "%.2f", ImGuiSliderFlags_AlwaysClamp);
        }
        ImGui::End();
        ImGui::Render();

        ising_run(graph, spins, J, h, k, temperature, rng, static_cast<std::size_t>(sweeps_per_frame));

        for (std::size_t i = 0; i < graph.size(); i++) {
            const std::uint32_t color = spins.get(i) ? 0xFF3DDC84 : 0xFF8B2FE0;
            for (std::size_t t = 0; t < texels_per_node; t++) {
                pixels[node_texels[i * texels_per_node + t]] = color;
            }
        }
        SDL_UpdateTexture(texture, nullptr, pixels.data(), tex_width * sizeof(std::uint32_t));
        SDL_RenderSetScale(renderer, 1.0f, 1.0f);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, &dst);
        SDL_RenderSetScale(renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    };

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg([](void* arg) { (*static_cast<decltype(frame)*>(arg))(); }, &frame, 0, true);
#else
    const int fps = 60;
    const std::uint64_t ticks_per_frame = SDL_GetPerformanceFrequency() / fps;
    std::uint64_t next_frame = SDL_GetPerformanceCounter();
    while (running) {
        frame();

        next_frame += ticks_per_frame;
        const std::uint64_t now = SDL_GetPerformanceCounter();
        if (now < next_frame) {
            SDL_Delay(static_cast<std::uint32_t>((next_frame - now) * 1000 / SDL_GetPerformanceFrequency()));
        } else {
            next_frame = now;
        }
    }
#endif

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
