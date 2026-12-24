/* HenchbotGondola_SetNavPoint__FP4MobyP4VEC4 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a gondola henchbot to a point.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate {
    char pad_00[0x38];
} Navigate;

typedef struct HenchbotState {
    char pad_00[0x5C];
    Navigate navigate;              /* 0x5C */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
} Moby;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *position, int now);

void HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point)
{
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&moby->state->navigate, point, 1);
}
