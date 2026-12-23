/* Level08Elevator_IsPlayerOnOrOver__FP4Mobyf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray down from the player and tells whether the first thing below is an object
 * that belongs to the same elevator.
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

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern PLAYER *g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info,
    const VEC3 *start, float endHeight, int flags, int unused);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *self, float height)
{
    CollSurfaceInfo info;
    VEC3 start;
    float distance[4];              /* only the first is used */

    distance[0] = 1000.0f;
    CopyVector(&start, &g_pActivePlayer->pos);
    start.y += 0.5f;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, &info, &start,
            start.y - G_dynaGrid[0].floorHeight, 0x48, 0)
        && info.type == 2 && info.moby->unk_5C == self->unk_5C)
        return 1;
    return 0;
}
