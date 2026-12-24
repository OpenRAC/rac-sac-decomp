/* GooSplasher_Update__FP4Mobyf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the splasher once the breakable tie it is attached to is broken.
 */

struct Tie;

typedef struct GooSplasherParams {
    const struct Tie *tie;              /* 0x00 */
} GooSplasherParams;

typedef struct Moby {
    char pad_00[0x54];
    GooSplasherParams *params;          /* 0x54 */
} Moby;

extern int TIE_IsBreakableDestroyed__FPC3Tie(const struct Tie *tie);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void GooSplasher_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (TIE_IsBreakableDestroyed__FPC3Tie(moby->params->tie)) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 1);
    }
}
