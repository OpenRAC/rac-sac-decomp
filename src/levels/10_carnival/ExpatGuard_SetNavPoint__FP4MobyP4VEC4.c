/* ExpatGuard_SetNavPoint__FP4MobyP4VEC4 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the guard a new navigation target, which has to be reachable.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
} Moby;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *pos, int requireReachable);

void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *pos)
{
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(moby->navigate, pos, 1);
}
