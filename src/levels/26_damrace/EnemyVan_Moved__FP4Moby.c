/* EnemyVan_Moved__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the enemy van was moved from outside.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_Moved__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct EnemyVanVars {
    char pad_00[0x98];
    VEC3 lastPos;           /* 0x98 */
} EnemyVanVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    EnemyVanVars *vars;      /* 0x58 */
} Moby;

extern void VehicleEnemy_Moved__FP4Moby(Moby *moby);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void EnemyVan_Moved__FP4Moby(Moby *moby)
{
    EnemyVanVars *v = moby->vars;
    VEC3 offset;

    Vec3Sub(&offset, &moby->pos, &v->lastPos);
    VehicleEnemy_Moved__FP4Moby(moby);
}
