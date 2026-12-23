/* Level08Elevator_IsPlayerUnder__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray up from the player and tells whether the first thing above is an object
 * that belongs to the same elevator.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x20];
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
extern const VEC3 G_UpVector;
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
    const VEC3 *start, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Level08Elevator_IsPlayerUnder__FP4Moby(Moby *self)
{
    CollSurfaceInfo info;
    VEC3 start;
    float distance[4];              /* only the first is used */

    distance[0] = 1000.0f;
    CopyVector(&start, &g_pActivePlayer->pos);
    start.y += 0.1f;
    if (self->pos.y < start.y)
        return 0;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(distance, &info, &start, &G_UpVector,
            8.5f, 0x48, 0, 0, 0)
        && info.type == 2 && info.moby->unk_5C == self->unk_5C)
        return 1;
    return 0;
}
