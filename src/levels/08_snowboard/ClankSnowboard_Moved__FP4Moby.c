/* ClankSnowboard_Moved__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when Clank's snowboard was moved from outside.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_Moved__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SnowboardVars {
    char pad_00[0xC4];
    VEC3 lastPos;           /* 0xC4 */
} SnowboardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x1C];
    SnowboardVars *vars;     /* 0x58 */
} Moby;

extern void ClankVehicle_SectionTranslate__FP4Moby(Moby *moby);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void ClankSnowboard_Moved__FP4Moby(Moby *moby)
{
    SnowboardVars *v = moby->vars;
    VEC3 offset;

    Vec3Sub(&offset, &moby->pos, &v->lastPos);
    ClankVehicle_SectionTranslate__FP4Moby(moby);
}
