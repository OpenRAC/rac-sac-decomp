/* Elevator_IsPlayerOnOrOver__FP4Mobyf -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray down from the player and tells whether it meets the elevator or
 * its button.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ElevatorState {
    char pad_00[8];
    struct Moby *button;                    /* 0x08 */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x58];
    ElevatorState *state;                   /* 0x58 */
    unsigned int id;                        /* 0x5C */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC4 normal;                            /* 0x00 */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern PLAYER *g_pActivePlayer;
extern float D_L22_002E9CC4;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info, const VEC3 *pos, float bottom, int flags, int ignore);
extern int Button_IsButtonOrCase__FP4MobyUi(Moby *button, unsigned int id);

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Sets up a ray down from a little above a position, with no hit found yet. */
static __inline__ void StartDownRay(float *height, VEC3 *start, const VEC4 *pos)
{
    *height = 1000.0f;
    CopyPosition(start, pos);
    start->y += 0.5f;
}

int Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *moby, float distance)
{
    ElevatorState *state = moby->state;
    float height;
    CollSurfaceInfo info;
    VEC3 pos;
    unsigned char hit;

    StartDownRay(&height, &pos, &g_pActivePlayer->pos);
    hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &info, &pos, pos.y - D_L22_002E9CC4, 0x48, 0);
    if (hit && info.type == 2) {
        if (info.moby->id == moby->id
            || (state->button != 0 && Button_IsButtonOrCase__FP4MobyUi(state->button, info.moby->id)))
            return 1;
    }
    return 0;
}
