/* IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params -- 332 bytes. LEVEL1.REL 0x027AA0 (30 placements).
 *
 * Not a match on an accepted profile. Closest: rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x20; 50 of 83 words differ. The compiled
 * body is 348 bytes.
 * With the gnu-ee-trial-divpad-blockmove compiler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh gnu-ee-trial-divpad-blockmove) and the
 * gnu-ee-20261015 preprocessor and assembler, a route this project has not
 * qualified, it links exactly at all 30 placements.
 *
 * Copies the leg parameter block into the state, clears four state words
 * and initializes the three leg manipulators.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_028C70.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
 */
typedef struct {
    unsigned char raw[0x58];    /* 0x00..0x57: w00, w04, w08, w0C, rest */
} IKLEG_Params;

typedef struct {
    IKLEG_Params head;  /* 0x00..0x57 */
    char pad58[0x2C];   /* 0x58..0x83 (w58 at 0x58, w5C at 0x5C) */
    int w84;            /* 0x84 */
    int w88;            /* 0x88 */
    char pad8C[0x64];   /* 0x8C..0xEF */
} IKLEG_State;

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *m, unsigned int a, unsigned int b);

void IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(IKLEG_State *s, IKLEG_Params *p)
{
    s->head = *p;
    s->w84 = 0;
    *(int *)(s->pad58 + 0) = 0;
    s->w88 = 0;
    *(int *)(s->pad58 + 4) = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi((char *)s + 0xF0, *(unsigned int *)(s->head.raw + 4), 1);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi((char *)s + 0x158, *(unsigned int *)(s->head.raw + 0xC), 1);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi((char *)s + 0x124, *(unsigned int *)(s->head.raw + 8), 1);
}
