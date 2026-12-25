/* OperaShared_KnockbackRestrict__FPvP4MobyPC4VEC3P13KnockbackData -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps an opera enemy inside the loose bounds of the stage while it is
 * knocked back.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct KnockbackData KnockbackData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern void OperaController_BoundPointLoose__FP4VEC3(VEC3 *point);

void OperaShared_KnockbackRestrict__FPvP4MobyPC4VEC3P13KnockbackData(
    void *context, Moby *moby, const VEC3 *velocity, KnockbackData *knockback)
{
    OperaController_BoundPointLoose__FP4VEC3(&moby->pos);
}
