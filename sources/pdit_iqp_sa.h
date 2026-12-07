#ifndef PDIT_IQP_SA_H
#define PDIT_IQP_SA_H

#include <ap_int.h>
#include <ap_fixed.h>

// Sweep configurations for Table I:
// 1) Problem-size scaling (D = 8): N = 16, 30, 64
// 2) Tree-radix scaling (N = 16):   D = 4, 8, 16
#define N 16          // Number of IQP integer variables
#define D 8           // Speculative tree radix: 4, 8, or 16
#define M 8           // Integer domain size: x_i in {0, 1, ..., M-1}

#if D == 4
    #define LOG2_D 2
#elif D == 8
    #define LOG2_D 3
#elif D == 16
    #define LOG2_D 4
#else
    #error "D must be 4, 8, or 16"
#endif

typedef ap_int<16> weight_t;
typedef ap_int<32> energy_t;
typedef ap_fixed<16, 8, AP_RND, AP_SAT> beta_e_t;
typedef ap_uint<16> prob_t;
typedef ap_uint<8> state_t;

void pdit_iqp_sa(
    const weight_t Q[N][N],   // Symmetric Q matrix (diagonal pre-halved: Q[i][i] = Q_ii / 2)
    const weight_t c[N],      // Linear bias vector
    state_t x_io[N],          // Initial state in, best integer state out
    energy_t &best_energy,
    beta_e_t beta_start,
    beta_e_t beta_step,
    ap_uint<16> seed,
    int num_steps
);

#endif