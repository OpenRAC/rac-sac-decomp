/* OperaLemur_ComparePoo__FPCvT0 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sort callback: orders two positions by their distance to the player, the nearer
 * one first.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z);
}

int OperaLemur_ComparePoo__FPCvT0(const void *a, const void *b)
{
    const VEC3 *player = &g_pActivePlayer->pos;

    return DistanceSquared(player, a) < DistanceSquared(player, b) ? -1 : 1;
}
