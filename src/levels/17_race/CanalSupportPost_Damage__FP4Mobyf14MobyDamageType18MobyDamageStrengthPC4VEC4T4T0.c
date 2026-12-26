/* CanalSupportPost_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the support post on the first hit and tells the building it holds up.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SupportPostParams {
    Moby *building;                 /* 0x00 */
} SupportPostParams;

typedef struct SupportPostState {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} SupportPostState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SupportPostParams *params;      /* 0x54 */
    SupportPostState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

extern void CanalBuildingCollapse_NotifySupportPostBroken__FP4Moby(Moby *building);

int CanalSupportPost_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *source)
{
    SupportPostState *state = self->state;
    SupportPostParams *params = self->params;

    if (self->mode == 1) {
        return 1;
    }
    self->flags |= 0x20;
    state->flags |= 8;
    self->mode = 1;
    CanalBuildingCollapse_NotifySupportPostBroken__FP4Moby(params->building);
    return 3;
}
