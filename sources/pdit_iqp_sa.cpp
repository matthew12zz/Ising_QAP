#include "pdit_iqp_sa.h"

// 16-bit Galois LFSR (emulates stochastic DW threshold sampling on FPGA)
ap_uint<16> step_lfsr(ap_uint<16> &state) {
#pragma HLS INLINE
    ap_uint<1> lsb = state[0];
    state >>= 1;
    if (lsb) state ^= 0xB400u;
    return state;
}

// Log-Domain Jacobian Logarithm: min*(a, b) = min(a, b) - ln(1 + exp(-|a - b|))
beta_e_t jacobian_min(beta_e_t a, beta_e_t b) {
#pragma HLS INLINE
    const beta_e_t corr_lut[16] = {
        0.693, 0.576, 0.474, 0.386, 0.313, 0.251, 0.201, 0.160,
        0.127, 0.100, 0.079, 0.062, 0.049, 0.038, 0.030, 0.023
    };
    beta_e_t diff = (a > b) ? (beta_e_t)(a - b) : (beta_e_t)(b - a);
    beta_e_t min_val = (a < b) ? a : b;

    ap_uint<4> idx = (diff >= (beta_e_t)4.0) ? (ap_uint<4>)15 : (ap_uint<4>)(diff.range(9, 6));
    beta_e_t corr = (diff >= (beta_e_t)4.0) ? (beta_e_t)0.0 : corr_lut[idx];
    return min_val - corr;
}

// Fermi-Dirac / Sigmoid Activation LUT: P(right) = 65535 / (1 + exp(delta_e))
prob_t sigmoid_thresh(beta_e_t delta_e) {
#pragma HLS INLINE
    const prob_t sig_lut[32] = {
        65514, 65479, 65423, 65331, 65180, 64935, 64538, 63901,
        62892, 61326, 58970, 55569, 50949, 45169, 38534, 31502,
        24584, 18357, 13179,  9167,  6237,  4178,  2769,  1821,
         1191,   776,   504,   327,   212,   137,    89,    57
    };
    beta_e_t shifted = delta_e + (beta_e_t)8.0;
    ap_uint<5> idx = (shifted <= (beta_e_t)0.0)  ? (ap_uint<5>)0 :
                     (shifted >= (beta_e_t)15.5) ? (ap_uint<5>)31 :
                     (ap_uint<5>)(shifted.range(11, 7));
    return sig_lut[idx];
}

// Parameterized Speculative Binary-Tree p-Dit Sampler (D = 4, 8, or 16)
ap_uint<LOG2_D> sample_pdit_tree(beta_e_t e[D], ap_uint<16> lfsr[LOG2_D]) {
#pragma HLS INLINE

#if D == 4
    // Level 1 (2 nodes)
    beta_e_t l1_0 = jacobian_min(e[0], e[1]);
    beta_e_t l1_1 = jacobian_min(e[2], e[3]);

    // Parallel Sigmoid Lookups (3 nodes)
    prob_t t_root   = sigmoid_thresh(l1_1 - l1_0);
    prob_t t_leaf_0 = sigmoid_thresh(e[1] - e[0]);
    prob_t t_leaf_1 = sigmoid_thresh(e[3] - e[2]);

    ap_uint<16> r0 = step_lfsr(lfsr[0]);
    ap_uint<16> r1 = step_lfsr(lfsr[1]);

    ap_uint<1> b1   = (r0 < t_root);
    ap_uint<1> b0_0 = (r1 < t_leaf_0);
    ap_uint<1> b0_1 = (r1 < t_leaf_1);

    ap_uint<1> b0 = b1 ? b0_1 : b0_0;
    return (b1, b0);

#elif D == 8
    // Level 2 (4 nodes)
    beta_e_t l2_0 = jacobian_min(e[0], e[1]);
    beta_e_t l2_1 = jacobian_min(e[2], e[3]);
    beta_e_t l2_2 = jacobian_min(e[4], e[5]);
    beta_e_t l2_3 = jacobian_min(e[6], e[7]);

    // Level 1 (2 nodes)
    beta_e_t l1_0 = jacobian_min(l2_0, l2_1);
    beta_e_t l1_1 = jacobian_min(l2_2, l2_3);

    // Parallel Sigmoid Lookups (7 nodes)
    prob_t t_root   = sigmoid_thresh(l1_1 - l1_0);
    prob_t t_mid_0  = sigmoid_thresh(l2_1 - l2_0);
    prob_t t_mid_1  = sigmoid_thresh(l2_3 - l2_2);
    prob_t t_leaf_0 = sigmoid_thresh(e[1] - e[0]);
    prob_t t_leaf_1 = sigmoid_thresh(e[3] - e[2]);
    prob_t t_leaf_2 = sigmoid_thresh(e[5] - e[4]);
    prob_t t_leaf_3 = sigmoid_thresh(e[7] - e[6]);

    ap_uint<16> r0 = step_lfsr(lfsr[0]);
    ap_uint<16> r1 = step_lfsr(lfsr[1]);
    ap_uint<16> r2 = step_lfsr(lfsr[2]);

    ap_uint<1> b2   = (r0 < t_root);
    ap_uint<1> b1_0 = (r1 < t_mid_0);
    ap_uint<1> b1_1 = (r1 < t_mid_1);
    ap_uint<1> b0_0 = (r2 < t_leaf_0);
    ap_uint<1> b0_1 = (r2 < t_leaf_1);
    ap_uint<1> b0_2 = (r2 < t_leaf_2);
    ap_uint<1> b0_3 = (r2 < t_leaf_3);

    ap_uint<1> b1 = b2 ? b1_1 : b1_0;
    ap_uint<2> branch = (b2, b1);
    ap_uint<1> b0 = (branch == 0) ? b0_0 :
                    (branch == 1) ? b0_1 :
                    (branch == 2) ? b0_2 : b0_3;

    return (b2, b1, b0);

#elif D == 16
    // Level 3 (8 nodes)
    beta_e_t l3[8];
#pragma HLS ARRAY_PARTITION variable=l3 complete
    for (int i = 0; i < 8; i++) {
#pragma HLS UNROLL
        l3[i] = jacobian_min(e[2 * i], e[2 * i + 1]);
    }

    // Level 2 (4 nodes)
    beta_e_t l2[4];
#pragma HLS ARRAY_PARTITION variable=l2 complete
    for (int i = 0; i < 4; i++) {
#pragma HLS UNROLL
        l2[i] = jacobian_min(l3[2 * i], l3[2 * i + 1]);
    }

    // Level 1 (2 nodes)
    beta_e_t l1_0 = jacobian_min(l2[0], l2[1]);
    beta_e_t l1_1 = jacobian_min(l2[2], l2[3]);

    ap_uint<16> r0 = step_lfsr(lfsr[0]);
    ap_uint<16> r1 = step_lfsr(lfsr[1]);
    ap_uint<16> r2 = step_lfsr(lfsr[2]);
    ap_uint<16> r3 = step_lfsr(lfsr[3]);

    // Root decision
    ap_uint<1> b3 = (r0 < sigmoid_thresh(l1_1 - l1_0));

    // Level 1 decisions
    ap_uint<1> b2_arr[2];
#pragma HLS ARRAY_PARTITION variable=b2_arr complete
    b2_arr[0] = (r1 < sigmoid_thresh(l2[1] - l2[0]));
    b2_arr[1] = (r1 < sigmoid_thresh(l2[3] - l2[2]));
    ap_uint<1> b2 = b2_arr[b3];

    // Level 2 decisions
    ap_uint<1> b1_arr[4];
#pragma HLS ARRAY_PARTITION variable=b1_arr complete
    for (int i = 0; i < 4; i++) {
#pragma HLS UNROLL
        b1_arr[i] = (r2 < sigmoid_thresh(l3[2 * i + 1] - l3[2 * i]));
    }
    ap_uint<2> idx2 = (b3, b2);
    ap_uint<1> b1 = b1_arr[idx2];

    // Level 3 decisions
    ap_uint<1> b0_arr[8];
#pragma HLS ARRAY_PARTITION variable=b0_arr complete
    for (int i = 0; i < 8; i++) {
#pragma HLS UNROLL
        b0_arr[i] = (r3 < sigmoid_thresh(e[2 * i + 1] - e[2 * i]));
    }
    ap_uint<3> idx3 = (b3, b2, b1);
    ap_uint<1> b0 = b0_arr[idx3];

    return (b3, b2, b1, b0);
#endif
}

// Top-Level Single-Core IQP Speculative p-Dit Simulated Annealing Engine
void pdit_iqp_sa(
    const weight_t Q[N][N],
    const weight_t c[N],
    state_t x_io[N],
    energy_t &best_energy,
    beta_e_t beta_start,
    beta_e_t beta_step,
    ap_uint<16> seed,
    int num_steps
) {
#pragma HLS INTERFACE m_axi port=Q offset=slave bundle=gmem0
#pragma HLS INTERFACE m_axi port=c offset=slave bundle=gmem1
#pragma HLS INTERFACE m_axi port=x_io offset=slave bundle=gmem2
#pragma HLS INTERFACE s_axilite port=best_energy
#pragma HLS INTERFACE s_axilite port=beta_start
#pragma HLS INTERFACE s_axilite port=beta_step
#pragma HLS INTERFACE s_axilite port=seed
#pragma HLS INTERFACE s_axilite port=num_steps
#pragma HLS INTERFACE s_axilite port=return

    weight_t Q_loc[N][N];
    weight_t c_loc[N];
    state_t x[N];
    state_t x_best[N];
#pragma HLS ARRAY_PARTITION variable=x complete dim=1
#pragma HLS ARRAY_PARTITION variable=x_best complete dim=1

    // Load Q matrix, linear bias c, and initial integer vector x into local BRAM/registers
    LOAD_I: for (int i = 0; i < N; i++) {
        x[i] = x_io[i];
        x_best[i] = x_io[i];
        c_loc[i] = c[i];
        LOAD_J: for (int j = 0; j < N; j++) {
            #pragma HLS PIPELINE II=1
            Q_loc[i][j] = Q[i][j];
        }
    }

    // Compute initial IQP objective: E = sum_{i != j} Q_ij x_i x_j + sum_i (Q_ii/2 x_i^2 + c_i x_i)
    // Note: Q[i][i] stores Q_ii / 2; off-diagonal Q[i][j] stores full symmetric Q_ij
    energy_t curr_e = 0;
    INIT_E_I: for (int i = 0; i < N; i++) {
        energy_t xi = (energy_t)x[i];
        curr_e += (energy_t)c_loc[i] * xi;
        INIT_E_J: for (int j = 0; j < N; j++) {
    #pragma HLS PIPELINE II=1
            curr_e += (energy_t)Q_loc[i][j] * xi * (energy_t)x[j];
        }
    }
    energy_t min_e = curr_e;

    ap_uint<16> lfsr[LOG2_D];
    #pragma HLS ARRAY_PARTITION variable=lfsr complete
    const ap_uint<16> lfsr_salts[4] = {0xACE1u, 0x1337u, 0xBEEFu, 0xCAFEu};
    for (int l = 0; l < LOG2_D; l++) {
        #pragma HLS UNROLL
        lfsr[l] = seed ^ lfsr_salts[l];
    }

    beta_e_t beta = beta_start;
    ap_uint<8> anchor = 0;

    STEP_LOOP: for (int step = 0; step < num_steps; step++) {
        state_t xi_curr = x[anchor];
        weight_t q_diag_half = Q_loc[anchor][anchor];
        // Phase 1: Compute local field h_i = 2 * sum_{j != i} Q_ij x_j + c_i in N cycles (II=1)
        // (In M3D DW crossbar, Ohm's Law + KCL collapses this loop into 1 analog read)
        energy_t off_diag_sum = 0;
        MAC_LOOP: for (int j = 0; j < N; j++) {
            #pragma HLS PIPELINE II=1
            if (j != anchor) {
                off_diag_sum += (energy_t)Q_loc[anchor][j] * (energy_t)x[j];
            }
        }
        energy_t h_i = (off_diag_sum << 1) + (energy_t)c_loc[anchor];
        // Phase 2: Evaluate D candidate integer values in D cycles (II=1)
        state_t cand_val[D];
        energy_t delta_E[D];
        beta_e_t scaled_E[D];
        #pragma HLS ARRAY_PARTITION variable=cand_val complete
        #pragma HLS ARRAY_PARTITION variable=delta_E complete
        #pragma HLS ARRAY_PARTITION variable=scaled_E complete

        energy_t xi_sq = (energy_t)xi_curr * (energy_t)xi_curr;

        CAND_LOOP: for (int m = 0; m < D; m++) {
        #pragma HLS PIPELINE II=1
            state_t k;
            if (M <= D) {
                // Exact full-domain p-int/p-dit evaluation when M <= D
                k = (m < M) ? (state_t)m : xi_curr;
            } else {
                // Tournament p-dit evaluation when M > D (leaf 0 = current state)
                if (m == 0) {
                    k = xi_curr;
                } else {
                    ap_uint<8> rnd = step_lfsr(lfsr[0]) & 0xFF;
                    while (rnd >= M) rnd -= M;
                    k = (state_t)rnd;
                }
            }
            cand_val[m] = k;
            energy_t dk = (energy_t)k - (energy_t)xi_curr;
            energy_t dk_sq = ((energy_t)k * (energy_t)k) - xi_sq;
            energy_t dE = (dk * h_i) + ((energy_t)q_diag_half * dk_sq);
            delta_E[m]  = dE;
            scaled_E[m] = (beta_e_t)((beta_e_t)dE * beta);
        }

        // Phase 3: 1-Cycle Speculative Binary-Tree p-Dit Sampler
        ap_uint<LOG2_D> win = sample_pdit_tree(scaled_E, lfsr);
        state_t x_new = cand_val[win];

        if (x_new != xi_curr) {
            x[anchor] = x_new;
            curr_e += delta_E[win];
            if (curr_e < min_e) {
                min_e = curr_e;
                SAVE_BEST: for (int i = 0; i < N; i++) {
                #pragma HLS UNROLL
                    x_best[i] = x[i];
                }
            }
        }
        // Advance anchor variable (0..N-1) and update beta after each sweep
        if (anchor + 1 == N){
            anchor = 0;
            beta += beta_step;
        }
        else anchor++;
    }
    best_energy = min_e;
    WRITE_OUT: for (int i = 0; i < N; i++){
        #pragma HLS PIPELINE II = 1
        x_io[i] = x_best[i];
    }
}