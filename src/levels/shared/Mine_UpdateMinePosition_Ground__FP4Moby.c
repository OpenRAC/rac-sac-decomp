/* Mine_UpdateMinePosition_Ground__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a mine on the ground bob up and down with an oscillator, then turns
 * it about the world up vector.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Oscillator {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Oscillator;

typedef struct MineState {
    char pad_00[0x30];
    float bobOffset;                /* 0x30 */
    char pad_34[0xCC];
    Oscillator bob;                 /* 0x100 */
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    MineState *state;               /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern void Mine_Rotate__FP4MobyPC4VEC3(Moby *moby, const VEC3 *up);

static __inline__ void Advance(Oscillator *osc)
{
    float x = osc->x;
    float y = osc->y;
    float nextX = osc->stepCos * x - osc->stepSin * y;
    float nextY = osc->stepCos * y + osc->stepSin * x;

    osc->x = nextX;
    osc->y = nextY;
}

void Mine_UpdateMinePosition_Ground__FP4Moby(Moby *moby)
{
    MineState *state = moby->state;
    float offset = state->bob.y * 0.25f;

    Advance(&state->bob);
    moby->pos.y += offset - state->bobOffset;
    state->bobOffset = offset;
    Mine_Rotate__FP4MobyPC4VEC3(moby, &G_UpVector);
}
