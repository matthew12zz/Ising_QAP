#include <iostream>
#include <cstdlib>
#include <cmath>
#include "../pdit_iqp_sa.h"

int main()
{
    std::srand(42);

    // 1. Generate a planted ground-truth integer vector x_true in {0..M-1}^N
    int x_true[N];
    for (int i = 0; i < N; i++)
    {
        x_true[i] = std::rand() % M;
    }

    // 2. Generate a random channel matrix H (scaled integer entries) and y = H * x_true
    int H[N][N];
    int y[N];
    for (int i = 0; i < N; i++)
    {
        int acc = 0;
        for (int j = 0; j < N; j++)
        {
            H[i][j] = (std::rand() % 5) - 2; // Small integers in {-2, -1, 0, 1, 2}
            acc += H[i][j] * x_true[j];
        }
        y[i] = acc;
    }

    // 3. Form symmetric IQP matrix Q = H^T H and linear bias c = -2 H^T y
    // Note: Scale by 2x so diagonal Q_ii / 2 = Q_ii is exact integer without rounding!
    weight_t Q_hw[N][N];
    weight_t c_hw[N];
    int const_offset = 0;

    for (int i = 0; i < N; i++)
    {
        const_offset += 2 * y[i] * y[i];
        int c_val = 0;
        for (int k = 0; k < N; k++)
        {
            c_val += -4 * H[k][i] * y[k]; // 2x scaled (-2 H^T y)
        }
        c_hw[i] = (weight_t)c_val;

        for (int j = 0; j < N; j++)
        {
            int q_val = 0;
            for (int k = 0; k < N; k++)
            {
                q_val += H[k][i] * H[k][j];
            }
            // Off-diagonal stores 2 * Q_ij (since double sum adds both (i,j) and (j,i))
            // Diagonal stores (2 * Q_ii) / 2 = Q_ii
            Q_hw[i][j] = (i == j) ? (weight_t)q_val : (weight_t)(2 * q_val);
        }
    }

    // 4. Initialize random starting state x_io
    state_t x_io[N];
    for (int i = 0; i < N; i++)
    {
        x_io[i] = (state_t)(std::rand() % M);
    }

    // 5. Run Vitis HLS Speculative Binary-Tree p-Dit IQP Solver
    energy_t best_energy = 0;
    int num_sweeps = 100;
    int num_steps = num_sweeps * N;
    beta_e_t beta_start = (beta_e_t)0.05;
    beta_e_t beta_step = (beta_e_t)((2.5 - 0.05) / num_sweeps);
    ap_uint<16> seed = 0x1234;

    pdit_iqp_sa(Q_hw, c_hw, x_io, best_energy, beta_start, beta_step, seed, num_steps);

    // 6. Independent software verification of final returned state x_io
    long long sw_check_energy = 0;
    long long residual_norm_sq = 0;
    for (int i = 0; i < N; i++)
    {
        sw_check_energy += (long long)c_hw[i] * (long long)x_io[i];
        for (int j = 0; j < N; j++)
        {
            sw_check_energy += (long long)Q_hw[i][j] * (long long)x_io[i] * (long long)x_io[j];
        }
        int hx_i = 0;
        for (int j = 0; j < N; j++)
        {
            hx_i += H[i][j] * (int)x_io[j];
        }
        int diff = y[i] - hx_i;
        residual_norm_sq += (long long)diff * diff;
    }

    std::cout << "========================================" << std::endl;
    std::cout << "Config: N = " << N << ", D = " << D << ", M = " << M << std::endl;
    std::cout << "HLS Reported Best Energy: " << best_energy << std::endl;
    std::cout << "SW Recomputed Energy:     " << sw_check_energy << std::endl;
    std::cout << "True Residual ||y-Hx||^2: " << residual_norm_sq << " (Optimal = 0)" << std::endl;
    std::cout << "========================================" << std::endl;

    if (best_energy != (energy_t)sw_check_energy)
    {
        std::cerr << "ERROR: Energy mismatch between HLS core and SW check!" << std::endl;
        return 1;
    }

    return 0;
}
