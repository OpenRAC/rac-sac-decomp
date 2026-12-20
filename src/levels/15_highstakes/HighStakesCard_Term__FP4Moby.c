/* HighStakesCard_Term__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the high-stakes card: when its active byte is set the line group
 * is stopped, and the positional sound is stopped in every case.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1639A8.c.
 */

struct Moby;
struct Line_Group;

typedef struct HighStakesCardState {
    unsigned char pad0[5];
    unsigned char active;               /* 0x05 */
    char pad1[0x24 - 6];
    char lines[0xAC - 0x24];            /* 0x24: embedded line group */
    unsigned int sound;                 /* 0xAC */
} HighStakesCardState;

typedef struct HighStakesMoby {
    char pad[0x58];
    HighStakesCardState *state;         /* 0x58 */
} HighStakesMoby;

extern void Line_Stop__FP10Line_Group(struct Line_Group *lines);
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void HighStakesCard_Term__FP4Moby(HighStakesMoby *self)
{
    HighStakesCardState *s = self->state;

    if (s->active != 0) {
        Line_Stop__FP10Line_Group((struct Line_Group *)s->lines);
    }
    SOUND_StopPositionalSound__FUib(s->sound, 1);
}
