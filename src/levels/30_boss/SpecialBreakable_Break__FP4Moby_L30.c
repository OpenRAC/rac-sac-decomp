/* SpecialBreakable_Break__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the object: throws its shrapnel and destroys it.
 */

struct Moby;
struct LWSHRAPNEL_Group;
struct VEC3;

extern struct LWSHRAPNEL_Group D_L30_003A0218;

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(struct LWSHRAPNEL_Group *group,
    const struct Moby *moby, const struct VEC3 **velocities);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void SpecialBreakable_Break__FP4Moby(struct Moby *moby)
{
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L30_003A0218, moby, 0);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
