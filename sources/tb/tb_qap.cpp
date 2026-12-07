#include <iostream>
#include "../pdit_qap_sa.h" 

int main() {
    // Standard QAPLIB nug12 Flow (F) and Distance (D) matrices (Optimal = 578)
    const weight_t F[N][N] = {
        {0,5,2,4,1,0,0,6,2,1,1,1},
        {5,0,3,0,2,2,2,0,4,5,0,0},
        {2,3,0,0,0,0,0,5,5,2,2,2},
        {4,0,0,0,5,2,2,10,0,0,5,5},
        {1,2,0,5,0,10,0,0,0,5,1,1},
        {0,2,0,2,10,0,5,1,1,5,4,0},
        {0,2,0,2,0,5,0,10,5,2,3,3},
        {6,0,5,10,0,1,10,0,0,0,5,0},
        {2,4,5,0,0,1,5,0,0,0,10,10},
        {1,5,2,0,5,5,2,0,0,0,5,0},
        {1,0,2,5,1,4,3,5,10,5,0,2},
        {1,0,2,5,1,0,3,0,10,0,2,0}
    };

    const weight_t D_mat[N][N] = {
        {0,1,2,3,1,2,3,4,2,3,4,5},
        {1,0,1,2,2,1,2,3,3,2,3,4},
        {2,1,0,1,3,2,1,2,4,3,2,3},
        {3,2,1,0,4,3,2,1,5,4,3,2},
        {1,2,3,4,0,1,2,3,1,2,3,4},
        {2,1,2,3,1,0,1,2,2,1,2,3},
        {3,2,1,2,2,1,0,1,3,2,1,2},
        {4,3,2,1,3,2,1,0,4,3,2,1},
        {2,3,4,5,1,2,3,4,0,1,2,3},
        {3,2,3,4,2,1,2,3,1,0,1,2},
        {4,3,2,3,3,2,1,2,2,1,0,1},
        {5,4,3,2,4,3,2,1,3,2,1,0}
    };

    ap_uint<8> perm[N] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    energy_t best_energy = 0;

    // Run 12,000 steps (1,000 sweeps), cooling beta from 0.05 to ~1.5
    beta_e_t beta_start = 0.05;
    beta_e_t beta_step  = 0.0015;
    ap_uint<16> seed    = 0x1234;
    int num_steps       = 12000;

    pdit_qap_sa(F, D_mat, perm, best_energy, beta_start, beta_step, seed, num_steps);

    std::cout << "Best Energy Found: " << best_energy << " (Optimal nug12 = 578)\n";
    std::cout << "Best Permutation:  ";
    for (int i = 0; i < N; i++) {
        std::cout << (int)perm[i] << " ";
    }
    std::cout << "\n";

    // Verify permutation validity (no duplicates)
    bool seen[N] = {false};
    for (int i = 0; i < N; i++) {
        if (perm[i] >= N || seen[perm[i]]) {
            std::cout << "ERROR: Invalid permutation!\n";
            return 1;
        }
        seen[perm[i]] = true;
    }

    return (best_energy <= 600) ? 0 : 1;
}
