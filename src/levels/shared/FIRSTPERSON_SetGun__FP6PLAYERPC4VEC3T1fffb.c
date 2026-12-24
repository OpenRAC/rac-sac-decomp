/* FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the first-person gun flag from the mode argument, copies two
 * vectors into the player block and stores three floats.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char   pad000[0x6AC];
    int    flags;            /* 0x6AC */
    char   pad6B0[0x6C];
    VEC3   s1;               /* 0x71C */
    VEC3   s2;               /* 0x728 */
    float  x;                /* 0x734 */
    char   pad738[8];
    float  y;                /* 0x740 */
    float  z;                /* 0x744 */
} Block;

void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(Block *blk, const VEC3 *first,
                                               const VEC3 *second,
                                               float fx, float fy, float fz,
                                               int mode)
{
    blk->flags = (blk->flags & ~4) | ((mode & 1) << 2);
    blk->s1 = *first;
    blk->s2 = *second;
    blk->x = fx;
    blk->y = fy;
    blk->z = fz;
}
