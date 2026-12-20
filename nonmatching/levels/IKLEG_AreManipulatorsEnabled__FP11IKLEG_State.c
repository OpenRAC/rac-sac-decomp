/* IKLEG_AreManipulatorsEnabled__FP11IKLEG_State -- 44 bytes. LEVEL1.REL 0x028320 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 5 of 11 words differ. The compiled body
 * is 40 bytes.
 * The three tests and the branches are equivalent, but retail computes the
 * final boolean into the return register, copies it into a second register,
 * and then copies it back in the return's delay slot. That ends one
 * instruction longer, so every branch offset differs. The compiled code
 * computes the boolean straight into the second register and makes a single
 * copy into the return register in the delay slot. Mismatch class is
 * register allocation.
 *
 * Returns whether all three leg manipulators (ankle, knee and hip) are
 * enabled, by testing their enabled bytes in that order.
 *
 * Reopen with a source form where the boolean passes through two layers,
 * such as an inline helper called by an outer inline whose result is
 * returned, or a macro-style boolean evaluation; a single helper, ternary
 * and early returns have already produced the shorter code.
 */
typedef struct IKLEG_Manipulator {
    unsigned char enabled;      /* 0x00 */
    char pad_01[0x33];
} IKLEG_Manipulator;

typedef struct IKLEG_State {
    char pad_00[0x58];
    float angle;                /* 0x58 */
    char pad_5C[0x28];
    float footAngle;            /* 0x84 */
    char pad_88[0x68];
    IKLEG_Manipulator hip;      /* 0xF0 */
    IKLEG_Manipulator knee;     /* 0x124 */
    IKLEG_Manipulator ankle;    /* 0x158 */
} IKLEG_State;

int IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(IKLEG_State *self)
{
    return self->ankle.enabled && self->knee.enabled && self->hip.enabled;
}
