/* Sharkaangler_CanSeePlayer__FP4MobyPC16FlashlightParams -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the shark angler's flashlight, when lit, reaches the target
 * or a point slightly above it. Its own link is flagged during the test.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Flashlight Flashlight;
typedef struct FlashlightParams FlashlightParams;

typedef struct {
    char pad_00[0xC];
    unsigned short linkFlags;   /* 0x0C */
    char pad_0E[0xA];
    Flashlight *light;          /* 0x18 */
    unsigned char lit;          /* 0x1C */
    char pad_1D[0x27];
    VEC3 lightPos;              /* 0x44 */
} SharkaanglerState;

typedef struct {
    char pad_00[0x58];
    SharkaanglerState *state;   /* 0x58 */
} Moby;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(Flashlight *light, const VEC3 *from, const VEC3 *high, const VEC3 *low, int a4);

int Sharkaangler_CanSeePlayer__FP4MobyPC16FlashlightParams(Moby *self, const FlashlightParams *params)
{
    SharkaanglerState *state = self->state;
    VEC3 target;
    VEC3 high;
    int seen;

    if (state->lit) {
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
        high = target;
        high.y += 0.2f;
        state->linkFlags |= 8;
        seen = Flashlight_Detect__FP10FlashlightPC4VEC3N21b(state->light, &state->lightPos, &high, &target, 1);
        state->linkFlags &= ~8;
    } else {
        seen = 0;
    }
    return seen;
}
