
/**
 * TODO: old code ignore me
 * 
 * A configuration sigma assigns each site i a spin s_i \in {+1,-1}.
 * The energy
 *      H(sigma) = -J*\Sigma_{ij}(s_i*s_j) - h*\Sigma_{i}(s_i), where:
 *          J is the coupling
 *          Sigma_{ij} runs through nearest-neighbor pairs <i j>
 *          h is the external field
 * Each configuration has probability
 *      P(sigma) = e^(-\beta*H(sigma)) / Z, where:
 *          \beta = 1/(k_B*T)
 *          Z = \Sigma{sigma} e^(-\beta*H(\sigma))
 * The correlation function between sites i and j is
 *      G(i,j) = <s_i s_j> - <s_i><s_j>, where:
 *          <s_i s_j> = \Sigma{\sigma} s_i(\sigma)*s_j(\sigma)*P(\sigma)
 *              it's the prob. that they agree minus the prob. that they disagree
 *              if they always agree, <s_i s_j> = +1
 *              if they always disagree, <s_i s_j> = -1
 *          the subtracted <s_i><s_j> term subtracts what that product would be
 *           if the spins were statistically independent
 *          <s_i> is the average value of s_i for site i
 *              <s_i> = \Sigma{\sigma} s_i(\sigma)*P(\sigma)
 *              it's the prob. that site i is up minus the prob. that site i is down
 *              <s_i> \in [-1, 1]
 *          <s_j> is the average value of s_j for site j
 *              <s_j> = \Sigma{\sigma} s_j(\sigma)*P(\sigma)
 *              it's the prob. that site j is up minus the prob, that site j is down
 *              <s_j> \in [-1, 1]
 * If s_i and s_j were independent events,
 *      <s_i s_j> = <s_i><s_j>
 *      G = <s_i><s_j> - <s_i><s_j> = 0
 */
