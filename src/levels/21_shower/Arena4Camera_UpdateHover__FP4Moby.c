/* Arena4Camera_UpdateHover__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the flying camera at its height above the ground, bobbing gently up
 * and down, and turns the bobbing phase a little further.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float field_0C;                         /* 0x0C */
    struct Moby *moby;                      /* 0x10 */
    int type;                               /* 0x14 */
    int field_18[2];                        /* 0x18 */
} CollSurfaceInfo;

typedef struct Arena4CameraState {
    char pad_00[0x160];
    float bobSin;                           /* 0x160 */
    float bobCos;                           /* 0x164 */
    float stepSin;                          /* 0x168 */
    float stepCos;                          /* 0x16C */
} Arena4CameraState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    Arena4CameraState *state;               /* 0x58 */
} Moby;

extern const float D_L21_002F9CC4;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info,
    const VEC3 *from, float bottom, int flags, int filter);

/* Finds how far below a point the ground is. */
static __inline__ int FindGround(const VEC3 *pos, float *ground, CollSurfaceInfo *info)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(ground, info, pos, pos->y - D_L21_002F9CC4, 0x38, 0);
}

void Arena4Camera_UpdateHover__FP4Moby(Moby *moby)
{
    Arena4CameraState *state = moby->state;
    CollSurfaceInfo info;
    float ground;
    float nextSin;
    float nextCos;

    if ((unsigned char)FindGround(&moby->pos, &ground, &info)) {
        moby->pos.y = moby->pos.y - ground + 3.0f + state->bobSin * 0.075f;
    }
    nextCos = state->bobCos * state->stepCos - state->bobSin * state->stepSin;
    nextSin = state->bobSin * state->stepCos + state->bobCos * state->stepSin;
    state->bobSin = nextSin;
    state->bobCos = nextCos;
}
