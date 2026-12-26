/* Skier_Moved__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the common code of the vehicles that the skier has moved. The retail code also works out how far it
 * went and counts through its two skis, without using either.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SkierVars {
    char pad_000[0x110];
    VEC3 lastPos;                           /* 0x110 */
} SkierVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    SkierVars *vars;                        /* 0x58 */
} Moby;

extern void VehicleEnemy_Moved__FP4Moby(Moby *moby);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Skier_Moved__FP4Moby(Moby *moby)
{
    SkierVars *vars = moby->vars;
    VEC3 moved;
    unsigned int i;

    Sub(&moved, &moby->pos, &vars->lastPos);
    for (i = 0; i < 2; i++) {
    }
    VehicleEnemy_Moved__FP4Moby(moby);
}
