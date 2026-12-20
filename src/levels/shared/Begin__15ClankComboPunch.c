/* Begin__15ClankComboPunch -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the base punch state, then spawns the fist streak effect from the
 * actor's stored record with the combo punch configuration.
 */

extern void Begin__5Punch(void *state);
extern void FistStreak_Spawn__FP4MobyPC16FistStreakConfig(void *moby, const void *config);
extern char D_L01_002AB4D8[];

struct ComboPunchActor {
    unsigned char reserved_0[0x260];
    void *field_260;
};

struct ComboPunchMachine {
    unsigned char reserved_0[0x10];
    struct ComboPunchActor *actor;
};

struct ComboPunchState {
    unsigned char reserved_0[0x4];
    struct ComboPunchMachine *machine;
};

void Begin__15ClankComboPunch(struct ComboPunchState *state)
{
    struct ComboPunchActor *actor;

    Begin__5Punch(state);
    actor = state->machine->actor;
    FistStreak_Spawn__FP4MobyPC16FistStreakConfig(actor->field_260, D_L01_002AB4D8);
}
