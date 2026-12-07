#include "pdit_qap_sa.h" 

// 16-bit Galois LFSR (emulates binary s-MTJ stochastic bit generation)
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

// Speculative Binary-Tree 8-Way p-Dit Sampler (1-Cycle Combinational MUX Tree)
ap_uint<3> sample_pdit_tree(beta_e_t e[D], ap_uint<16> &lfsr0, ap_uint<16> &lfsr1, ap_uint<16> &lfsr2) {
#pragma HLS INLINE
    // Stage A: Log-Domain Tree Reduction
    beta_e_t l1_0 = jacobian_min(e[0], e[1]);
    beta_e_t l1_1 = jacobian_min(e[2], e[3]);
    beta_e_t l1_2 = jacobian_min(e[4], e[5]);
    beta_e_t l1_3 = jacobian_min(e[6], e[7]);

    beta_e_t l0_0 = jacobian_min(l1_0, l1_1);
    beta_e_t l0_1 = jacobian_min(l1_2, l1_3);

    // Stage B: Parallel Sigmoid Threshold Lookups
    prob_t t_root   = sigmoid_thresh(l0_1 - l0_0);
    prob_t t_mid_0  = sigmoid_thresh(l1_1 - l1_0);
    prob_t t_mid_1  = sigmoid_thresh(l1_3 - l1_2);
    prob_t t_leaf_0 = sigmoid_thresh(e[1] - e[0]);
    prob_t t_leaf_1 = sigmoid_thresh(e[3] - e[2]);
    prob_t t_leaf_2 = sigmoid_thresh(e[5] - e[4]);
    prob_t t_leaf_3 = sigmoid_thresh(e[7] - e[6]);

    // Stage C: Parallel Binary s-MTJ / LFSR Comparisons
    ap_uint<16> r0 = step_lfsr(lfsr0);
    ap_uint<16> r1 = step_lfsr(lfsr1);
    ap_uint<16> r2 = step_lfsr(lfsr2);

    ap_uint<1> b2   = (r0 < t_root);
    ap_uint<1> b1_0 = (r1 < t_mid_0);
    ap_uint<1> b1_1 = (r1 < t_mid_1);
    ap_uint<1> b0_0 = (r2 < t_leaf_0);
    ap_uint<1> b0_1 = (r2 < t_leaf_1);
    ap_uint<1> b0_2 = (r2 < t_leaf_2);
    ap_uint<1> b0_3 = (r2 < t_leaf_3);

    // Stage D: Speculative Combinational MUX Tree
    ap_uint<1> b1 = b2 ? b1_1 : b1_0;
    ap_uint<2> branch = (b2, b1);
    ap_uint<1> b0 = (branch == 0) ? b0_0 :
                    (branch == 1) ? b0_1 :
                    (branch == 2) ? b0_2 : b0_3;

    return (b2, b1, b0);
}

// Top-Level Single-Core QAP p-Dit Simulated Annealing Engine
void pdit_qap_sa(
    const weight_t F[N][N],
    const weight_t D_mat[N][N],
    ap_uint<8> perm[N],
    energy_t &best_energy,
    beta_e_t beta_start,
    beta_e_t beta_step,
    ap_uint<16> seed,
    int num_steps
) {
#pragma HLS INTERFACE m_axi port=F offset=slave bundle=gmem0
#pragma HLS INTERFACE m_axi port=D_mat offset=slave bundle=gmem1
#pragma HLS INTERFACE m_axi port=perm offset=slave bundle=gmem2
#pragma HLS INTERFACE s_axilite port=best_energy
#pragma HLS INTERFACE s_axilite port=beta_start
#pragma HLS INTERFACE s_axilite port=beta_step
#pragma HLS INTERFACE s_axilite port=seed
#pragma HLS INTERFACE s_axilite port=num_steps
#pragma HLS INTERFACE s_axilite port=return

    weight_t F_loc[N][N];
    weight_t D_loc[N][N];
    ap_uint<8> p[N];
    ap_uint<8> p_best[N];
#pragma HLS ARRAY_PARTITION variable=p complete dim=1
#pragma HLS ARRAY_PARTITION variable=p_best complete dim=1

    // Load matrices and initial permutation into local memory
    LOAD_I: for (int i = 0; i < N; i++) {
        p[i] = perm[i];
        p_best[i] = perm[i];
        LOAD_J: for (int j = 0; j < N; j++) {
#pragma HLS PIPELINE II=1
            F_loc[i][j] = F[i][j];
            D_loc[i][j] = D_mat[i][j];
        }
    }

    // Compute initial total QAP energy
    energy_t curr_e = 0;
    INIT_E_I: for (int i = 0; i < N; i++) {
        INIT_E_J: for (int j = 0; j < N; j++) {
#pragma HLS PIPELINE II=1
            curr_e += (energy_t)D_loc[i][j] * (energy_t)F_loc[p[i]][p[j]];
        }
    }
    energy_t min_e = curr_e;

    ap_uint<16> lfsr0 = seed ^ 0xACE1u;
    ap_uint<16> lfsr1 = seed ^ 0x1337u;
    ap_uint<16> lfsr2 = seed ^ 0xBEEFu;

    beta_e_t beta = beta_start;
    ap_uint<8> anchor = 0;

    STEP_LOOP: for (int step = 0; step < num_steps; step++) {
        ap_uint<8> cand_j[D];
        energy_t delta_E[D];
        beta_e_t scaled_E[D];
#pragma HLS ARRAY_PARTITION variable=cand_j complete
#pragma HLS ARRAY_PARTITION variable=delta_E complete
#pragma HLS ARRAY_PARTITION variable=scaled_E complete

        // Candidate 0 is always "stay" (no swap)
        cand_j[0]   = anchor;
        delta_E[0]  = 0;
        scaled_E[0] = 0;

        // Evaluate candidate swap partners
        CAND_LOOP: for (int m = 1; m < D; m++) {
            // Modulo N via fast comparison (works for any N, even non-power-of-two like N=12)
            //generate random pairs
            ap_uint<8> j = step_lfsr(lfsr0) & 0x0F;
            if (j >= N) j -= N;
            if (j == anchor) j = (anchor + 1 == N) ? (ap_uint<8>)0 : (ap_uint<8>)(anchor + 1);
            cand_j[m] = j;

            energy_t dE = 0;
            ap_uint<8> a = p[anchor];
            ap_uint<8> b = p[j];

            MAC_LOOP: for (int k = 0; k < N; k++) { //calculate the total dE for each candidate swap
#pragma HLS PIPELINE II=1
                if (k != anchor && k != j) {
                    ap_uint<8> pk = p[k];
                    dE += 2 * ((energy_t)F_loc[anchor][k] - (energy_t)F_loc[j][k]) *
                              ((energy_t)D_loc[b][pk] - (energy_t)D_loc[a][pk]);
                }
            }
            delta_E[m]  = dE;
            scaled_E[m] = (beta_e_t)((beta_e_t)dE * beta);
        }

        // Sample winning swap using 1-cycle Speculative Binary-Tree p-Dit Sampler
        ap_uint<3> win = sample_pdit_tree(scaled_E, lfsr0, lfsr1, lfsr2);

        if (win != 0) {
            ap_uint<8> j_win = cand_j[win];
            ap_uint<8> tmp = p[anchor];
            p[anchor] = p[j_win];
            p[j_win] = tmp;
            curr_e += delta_E[win];

            if (curr_e < min_e) {
                min_e = curr_e;
                SAVE_BEST: for (int i = 0; i < N; i++) {
#pragma HLS UNROLL
                    p_best[i] = p[i];
                }
            }
        }

        // Advance anchor location (0..N-1) and slowly cool (increase beta) every sweep
        if (anchor + 1 == N) {
            anchor = 0;
            beta += beta_step;
        } else {
            anchor++;
        }
    }

    best_energy = min_e;
    WRITE_OUT: for (int i = 0; i < N; i++) {
#pragma HLS PIPELINE II=1
        perm[i] = p_best[i];
    }
}
