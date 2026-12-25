/* PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4 -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a powerup. When no moby is free, the one of the same type that lies
 * farthest from the player, leaving out the modes 3 to 5, makes room for it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x3A];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyType;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

Moby *PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(const MobyType *type, unsigned int uid, const MATRIX4 *transform)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(type, uid, transform, 0xFF, 0);
    const VEC3 *playerPos;
    Moby *farthest;
    float farthestDistance;
    Moby *end;

    if (moby != 0) {
        return moby;
    }
    farthest = 0;
    farthestDistance = -1.0f;
    moby = type->mobys;
    end = moby + type->numMobys;
    playerPos = &g_pActivePlayer->pos;
    for (; moby != end; moby++) {
        if (moby->mode < 3 || moby->mode > 5) {
            float distance = DistanceSquared(&moby->pos, playerPos);

            if (distance > farthestDistance) {
                farthestDistance = distance;
                farthest = moby;
            }
        }
    }
    if (farthest != 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(farthest, 1);
        return MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(type, uid, transform, 0xFF, 0);
    }
    return 0;
}
