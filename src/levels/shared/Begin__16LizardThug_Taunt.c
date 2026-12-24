/* Begin__16LizardThug_Taunt -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the taunt machine's begin hook on the state, then begins the shared
 * arena play animation.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Begin__19LizardThug_PumpFist.c.
 */

struct TauntMachine {
    unsigned char pad_00[0x60];
    short f_60;                                 /* this adjustment */
    unsigned char pad_62[2];
    void (*f_64)(void *self);
};

struct State {
    unsigned char pad_00[8];
    struct TauntMachine *field_08;              /* 0x08 */
};

extern void Begin__13ArenaPlayAnim(struct State *state);

void Begin__16LizardThug_Taunt(struct State *state)
{
    state->field_08->f_64((char *)state + state->field_08->f_60);
    Begin__13ArenaPlayAnim(state);
}
