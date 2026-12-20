/* Begin__23KingpinState_Suspicious -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the two suspicion counters of the kingpin's state record, sets the
 * flag byte on the actor's data block and changes to the first substate.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Begin__23Doppleganger_Suspicious.c.
 */

struct KingpinSuspiciousCounters {
    unsigned int field_00;      /* 0x00 */
    char pad_04[4];
    unsigned int field_08;      /* 0x08 */
};

struct KingpinSuspiciousActorData {
    unsigned char pad_00[0x78];
    unsigned char field_78;     /* 0x78 */
};

struct KingpinSuspiciousActor {
    unsigned char pad_00[0x58];
    struct KingpinSuspiciousActorData *data;    /* 0x58 */
};

struct KingpinSuspiciousMachine {
    unsigned char pad_00[0xC];
    struct KingpinSuspiciousCounters *counters; /* 0x0C */
    struct KingpinSuspiciousActor *actor;       /* 0x10 */
};

struct KingpinSuspiciousState {
    unsigned char pad_00[0x4];
    struct KingpinSuspiciousMachine *machine;   /* 0x04 */
};

extern void ChangeSubstate__23KingpinState_SuspiciousUi(struct KingpinSuspiciousState *state,
                                                        unsigned int substate);

void Begin__23KingpinState_Suspicious(struct KingpinSuspiciousState *state)
{
    struct KingpinSuspiciousMachine *machine;
    struct KingpinSuspiciousCounters *counters;
    struct KingpinSuspiciousActor *actor;

    machine = state->machine;
    counters = machine->counters;
    actor = machine->actor;
    counters->field_08 = 0;
    counters->field_00 = 0;
    actor->data->field_78 = 1;
    ChangeSubstate__23KingpinState_SuspiciousUi(state, 0);
}
