/* organ's drawbar groups by hand: the compiled loops spilled their registers.
 * Each routine adds one group into a voice's 64 dry samples, scratch[0..63], from the phase scratch that render()
 * wrote: scratch[64 + i] the row index (0..511), scratch[128 + i] the Q15 fraction in the low half and the half
 * cycle's sign in the high half. The gain is read from `gain`, which moves `step` bytes a sample (0: one gain for
 * the block, 4: one a sample). The arithmetic is tone.hpp's, operation for operation.
 * The next sample's row addresses are made one turn ahead (a pointer register made from a data register is not
 * ready at once); the last sample is the macro once more behind the loop, so nothing is read past the 64 indexes.
 * A CSYNC behind each loop, before the return (the freeze advisory of 2026-11-30). */

/* scratch[i] += product_q15(dual_wave(a, b, index, fraction, sign, band), gain) */
.macro DUAL_SAMPLE next
    R3 = W[P1++] (X);                       /* a[index] */
    R5 = W[P2++] (X);                       /* b[index] */
    R4 = W[P1] (X);                         /* a[index + 1] */
    R6 = W[P2] (X);                         /* b[index + 1] */
    R3 = PACK(R5.L, R3.L) || R1 = [I1++];   /* the bases; the fraction */
    R4 = PACK(R6.L, R4.L) || R2 = [I2++M2]; /* the neighbours; the gain */
.if \next
    R0 = [I0++];                            /* the next index */
    P1 = R0;
    P2 = R0;
.endif
    R4 = R4 -|- R3;
    R4.H = R4.H * R1.L, R4.L = R4.L * R1.L (T);
    R4 = R4 +|+ R3;
    R5 = R1 >>> 16;                         /* the sign: 0 or -1 */
.if \next
    P1 = P4 + (P1 << 1);
    P2 = P5 + (P2 << 1);
.endif
    /* floor((first * (32768 - band) + second * band) / 128)
     * is the original signed interpolation, including its final rounding. */
    A0 = R4.L * R7.L (IS);
    R4 = (A0 += R4.H * R7.H) (IS);
    R4 = R4 ^ R5;
    R4 = R4 - R5;
    R4 = R4 >>> 7;
    R2 = R2 << 1;
    (R1:0) = R4 * R2 (IS,NS);
    R0 = ALIGN16(R1, R0);
    R1 = [P0];
    R1 = R1 + R0;
.if \next
.Lgd_end:
.endif
    [P0++] = R1;
.endm

/* void organ_group_dual(int* scratch, const int16_t* a, const int16_t* b, int band, const int* gain, int step) */
.text
.align 4
.global _organ_group_dual
.type _organ_group_dual, STT_FUNC
_organ_group_dual:
    [--SP] = (R7:4, P5:3);
    P0 = R0;                    /* the sums */
    P4 = R1;                    /* row a */
    P5 = R2;                    /* row b */
    R7 = [SP + 40];             /* band, strictly between 0 and 32768 */
    R1 = 1;
    R1 <<= 15;
    R1 = R1 - R7;
    R7 = PACK(R7.L, R1.L);      /* Q15 weights for the two rows */
    R3 = [SP + 44];             /* gain */
    R2 = [SP + 48];             /* its step in bytes */
    [--SP] = L0;
    [--SP] = L1;
    [--SP] = L2;
    I2 = R3;
    M2 = R2;
    /* This callback uses only linear addresses, regardless of caller DAG setup. */
    R1 = 0;
    L0 = R1;
    L1 = R1;
    L2 = R1;
    I0 = R0;
    R1 = 256;
    M0 = R1;
    I0 += M0;                   /* the indexes */
    I1 = I0;
    I1 += M0;                   /* the fractions and signs */
    R0 = [I0++];
    P1 = R0;
    P2 = R0;
    P1 = P4 + (P1 << 1);
    P2 = P5 + (P2 << 1);
    P3 = 63;
    LSETUP(.Lgd_top, .Lgd_end) LC0 = P3;
.Lgd_top:
    DUAL_SAMPLE 1
    DUAL_SAMPLE 0
    CSYNC;
    L2 = [SP++];
    L1 = [SP++];
    L0 = [SP++];
    (R7:4, P5:3) = [SP++];
    RTS;
.size _organ_group_dual, .-_organ_group_dual

/* scratch[i] += (lookup(a, index, fraction, sign) * gain) >> 7 */
.macro SINGLE_SAMPLE next
    R3 = W[P1++] (X);                       /* a[index] */
    R4 = W[P1] (X);                         /* a[index + 1] */
    R1 = [I1++];                            /* the fraction */
    R4 = R4 - R3 (NS) || R2 = [I2++M2];     /* the gain */
.if \next
    R0 = [I0++];                            /* the next index */
    P1 = R0;
.endif
    R4.L = R4.L * R1.L (T);
    R4 = R4.L (X);
.if \next
    P1 = P4 + (P1 << 1);
.endif
    R4 = R4 + R3;
    R5 = R1 >>> 16;
    R4 = R4 ^ R5;
    R4 = R4 - R5;
    R4 *= R2;
    R4 = R4 >>> 7;
    R1 = [P0];
    R1 = R1 + R4;
.if \next
.Lgs_end:
.endif
    [P0++] = R1;
.endm

/* void organ_group_single(int* scratch, const int16_t* a, const int* gain, int step) */
.align 4
.global _organ_group_single
.type _organ_group_single, STT_FUNC
_organ_group_single:
    [--SP] = (R7:4, P5:3);
    P0 = R0;                    /* the sums */
    P4 = R1;                    /* the row */
    R3 = [SP + 40];             /* its step in bytes */
    [--SP] = L0;
    [--SP] = L1;
    [--SP] = L2;
    I2 = R2;                    /* gain */
    M2 = R3;
    /* This callback uses only linear addresses, regardless of caller DAG setup. */
    R1 = 0;
    L0 = R1;
    L1 = R1;
    L2 = R1;
    I0 = R0;
    R1 = 256;
    M0 = R1;
    I0 += M0;                   /* the indexes */
    I1 = I0;
    I1 += M0;                   /* the fractions and signs */
    R0 = [I0++];
    P1 = R0;
    P1 = P4 + (P1 << 1);
    P3 = 63;
    LSETUP(.Lgs_top, .Lgs_end) LC0 = P3;
.Lgs_top:
    SINGLE_SAMPLE 1
    SINGLE_SAMPLE 0
    CSYNC;
    L2 = [SP++];
    L1 = [SP++];
    L0 = [SP++];
    (R7:4, P5:3) = [SP++];
    RTS;
.size _organ_group_single, .-_organ_group_single
