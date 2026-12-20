/* Begin__23ExpatGondola_Reposition -- 52 bytes. LEVEL11.REL 0x0D1B70 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 13 words differ.
 * The loads, stores and call are all present, but the compiled code hands
 * the actor, counter and data pointers to different temporary registers
 * than retail. The two data-field stores also land in the opposite order
 * around the call's delay slot. Mismatch class: register allocation, with a
 * small scheduling knock-on.
 *
 * Begin handler for the gondola reposition state: it follows the state's
 * machine to the actor and a counter, clears the counter and two fields in
 * the actor's data block, then calls the nav-point calculation.
 *
 * Reopen with the counter and data pointers dereferenced inline at each
 * store rather than hoisted into named locals.
 */
/* Begin__23ExpatGondola_Reposition -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two counters and calls CalcNavPoint for the reposition state.
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Begin__18ArenaAmoeboid_Roar.c.
 */

typedef struct MobyState {
    char pad_00[0xA0];
    int field_a0;               /* 0xA0 */
    int field_a4;               /* 0xA4 */
} MobyState;

typedef struct Moby {
    char pad_00[0x58];
    MobyState *data;            /* 0x58 */
} Moby;

typedef struct Machine {
    char pad_00[0xC];
    int *counter;               /* 0x0C */
    Moby *actor;                /* 0x10 */
} Machine;

typedef struct State {
    char pad_00[0x4];
    Machine *machine;           /* 0x04 */
} State;

extern void CalcNavPoint__23ExpatGondola_RepositionP4Moby(State *state);

void Begin__23ExpatGondola_Reposition(State *state)
{
    Machine *machine = state->machine;
    Moby *actor = machine->actor;
    int *counter = machine->counter;
    MobyState *data = actor->data;

    *counter = 0;
    data->field_a4 = 0;
    data->field_a0 = 0;
    CalcNavPoint__23ExpatGondola_RepositionP4Moby(state);
}
