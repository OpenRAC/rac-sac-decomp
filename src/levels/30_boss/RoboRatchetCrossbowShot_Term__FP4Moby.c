/* RoboRatchetCrossbowShot_Term__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the crossbow shot: when its active byte is set both line groups
 * are stopped, and the positional sound is stopped in every case.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1639A8.c.
 * Adapted from rac-sac-decomp src/levels/15_highstakes/HighStakesCard_Term__FP4Moby.c.
 */

struct Moby;
struct Line_Group;

typedef struct RoboRatchetCrossbowShotState {
    unsigned char pad_00[0x7C];
    unsigned char lines_a[0xDC - 0x7C];    /* 0x7C: first line group */
    unsigned char lines_b[0x194 - 0xDC];   /* 0xDC: second line group */
    unsigned char active;                  /* 0x194 */
    unsigned char pad_195[0x19C - 0x195];
    unsigned int sound;                    /* 0x19C */
} RoboRatchetCrossbowShotState;

typedef struct RoboRatchetCrossbowShotMoby {
    unsigned char pad[0x58];
    RoboRatchetCrossbowShotState *state;   /* 0x58 */
} RoboRatchetCrossbowShotMoby;

extern void Line_Stop__FP10Line_Group(struct Line_Group *lines);
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void RoboRatchetCrossbowShot_Term__FP4Moby(RoboRatchetCrossbowShotMoby *self)
{
    RoboRatchetCrossbowShotState *s = self->state;

    if (s->active != 0) {
        Line_Stop__FP10Line_Group((struct Line_Group *)s->lines_a);
        Line_Stop__FP10Line_Group((struct Line_Group *)s->lines_b);
    }
    SOUND_StopPositionalSound__FUib(s->sound, 1);
}
