/* Level05Elevator_IsPlayerOnOrOver__FP4Mobyf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray down from the player and tells whether the first thing below is an object
 * that shares the value at 0x5C of this elevator.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x5C];
    unsigned int unk_5C;            /* 0x5C */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    float unk_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

extern PLAYER *g_pActivePlayer;
extern float D_L13_002C9044;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info,
    const VEC3 *start, float endHeight, int flags, int unused);

static __inline__ void CopyVector(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

int Level05Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *self, float height)
{
    CollSurfaceInfo info;
    VEC3 start;
    float distance;

    distance = 1000.0f;
    CopyVector(&start.x, &g_pActivePlayer->pos.x);
    start.y += 0.5f;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &start,
            start.y - D_L13_002C9044, 0x48, 0)
        && info.type == 2 && info.moby->unk_5C == self->unk_5C)
        return 1;
    return 0;
}
