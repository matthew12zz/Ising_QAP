#ifndef PDIT_QAP_SA_H
#define PDIT_QAP_SA_H

#include <ap_int.h>
#include <ap_fixed.h>

#define N 12          // QAPLIB nug12 size (12 facilities/locations)
#define D 8           // p-Dit radix (1 stay + 7 candidate swaps)

typedef ap_int<16> weight_t;
typedef ap_int<32> energy_t;
// Q8.8 fixed-point with automatic saturation (prevents LUT overflow at cold beta)
typedef ap_fixed<16, 8, AP_RND, AP_SAT> beta_e_t;
typedef ap_uint<16> prob_t;

void pdit_qap_sa(
    const weight_t F[N][N],
    const weight_t D_mat[N][N],
    ap_uint<8> perm[N],
    energy_t &best_energy,
    beta_e_t beta_start,
    beta_e_t beta_step,
    ap_uint<16> seed,
    int num_steps
);

#endif
