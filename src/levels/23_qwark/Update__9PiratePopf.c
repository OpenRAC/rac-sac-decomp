/* Update__9PiratePopf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the pirate pop: destroys its particle group when
 * the group has no live particles, then destroys its moby.
 */

typedef struct PAR_Group {
    char pad_00[0x24];
    int count;           /* 0x24 */
} PAR_Group;

typedef struct PiratePopfMoby {
    char pad_00[0x10];
} PiratePopfMoby;

typedef struct PiratePopState {
    char pad_00[0x0C];
    PAR_Group *group;    /* 0x0C */
    PiratePopfMoby *moby; /* 0x10 */
} PiratePopState;

typedef struct PiratePop {
    char pad_00[0x04];
    PiratePopState *state; /* 0x04 */
} PiratePop;

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void MOBY_DestroyMoby__FP4MobybN21(PiratePopfMoby *moby, int a, int b, int c);

void Update__9PiratePopf(PiratePop *self, float dt)
{
    PiratePopState *state;
    PAR_Group *group;
    PiratePopfMoby *moby;

    state = self->state;
    group = state->group;
    moby = state->moby;
    if (group->count > 0) {
        return;
    }
    PAR_DestroyGroup__FP9PAR_Group(group);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
