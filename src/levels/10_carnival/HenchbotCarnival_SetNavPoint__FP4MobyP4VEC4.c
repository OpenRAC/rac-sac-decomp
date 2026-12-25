/* HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the henchbot's navigation a new target position. The status that the
 * call returns is not used.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
} Moby;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const void *pos, int now);

void HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(Moby *self, VEC4 *pos)
{
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, pos, 1);
}
