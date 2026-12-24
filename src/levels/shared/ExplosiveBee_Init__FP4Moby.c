/* ExplosiveBee_Init__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two ribbons of a bee, with their own look for a bee of kind 2, and
 * starts both at its position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct RIBBON_LinearSettings {
    char pad_00[0xC];
    unsigned int startColor;        /* 0x0C */
    unsigned int endColor;          /* 0x10 */
    char pad_14[0x14];
} RIBBON_LinearSettings;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x14];
    const RIBBON_LinearSettings *settings; /* 0x14 */
    char pad_18[4];
} RIBBON_LinearGroup;

typedef struct BeeState {
    char pad_00[0x68];
    RIBBON_LinearGroup ribbons[2];  /* 0x68 */
    char pad_A0[0x10];
    int kind;                       /* 0xB0 */
} BeeState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    char pad_10[0x20];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BeeState *state;                /* 0x58 */
} Moby;

extern int g_explosiveBee_RibbonSys;
extern int g_explosiveBee_RocketRibbonSys;
extern const RIBBON_LinearSettings D_L03_002955F8;
extern const RIBBON_LinearSettings D_L03_00295738;
extern const RIBBON_LinearSettings D_L03_00295760;

extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RIBBON_LinearGroup *group, int system, const RIBBON_LinearSettings *settings);
extern void ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RIBBON_LinearGroup *group, const VEC3 *pos,
                                                                        const VEC4 *side);

int ExplosiveBee_Init__FP4Moby(Moby *self)
{
    BeeState *state = self->state;

    if (state->kind == 2) {
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            &state->ribbons[0], g_explosiveBee_RocketRibbonSys, &D_L03_00295760);
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            &state->ribbons[1], g_explosiveBee_RocketRibbonSys, &D_L03_00295738);
    } else {
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            &state->ribbons[0], g_explosiveBee_RibbonSys, &D_L03_002955F8);
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            &state->ribbons[1], g_explosiveBee_RibbonSys, &D_L03_002955F8);
    }
    ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbons[0], &self->pos, &self->right);
    ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbons[1], &self->pos, &self->right);
    return 1;
}
