CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -MMD -MP $(shell pkg-config --cflags sdl2) \
    -Iexternal/imgui -Iexternal/imgui/backends
LDLIBS   := $(shell pkg-config --libs sdl2)

SRCS_IMGUI := \
    $(wildcard external/imgui/*.cpp) \
    external/imgui/backends/imgui_impl_sdl2.cpp \
    external/imgui/backends/imgui_impl_sdlrenderer2.cpp
SRCS := $(wildcard src/*.cpp) $(SRCS_IMGUI)
OBJS := $(SRCS:%.cpp=build/%.o)

build/ising: $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

WEB_CXXFLAGS := $(filter-out $(shell pkg-config --cflags sdl2),$(CXXFLAGS))
WEB_FLAGS := -sUSE_SDL=2
WEB_LDFLAGS := $(WEB_FLAGS) -O2 \
    -sALLOW_MEMORY_GROWTH=1 \
    -sMINIFY_HTML=0 \
    --preload-file external/imgui/misc/fonts/Roboto-Medium.ttf \
    --shell-file web/shell.html
WEB_OBJS := $(SRCS:%.cpp=build-web/%.o)

build-web/index.html: $(WEB_OBJS) web/shell.html
	em++ -o $@ $(WEB_OBJS) $(WEB_LDFLAGS)

build-web/%.o: %.cpp
	@mkdir -p $(dir $@)
	em++ $(WEB_CXXFLAGS) $(WEB_FLAGS) -c $< -o $@

web: build-web/index.html

serve: web
	python3 -m http.server -d build-web 8000

clean:
	rm -rf build build-web

.PHONY: clean web serve

-include $(OBJS:.o=.d) $(WEB_OBJS:.o=.d)
