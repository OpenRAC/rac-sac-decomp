/* Begin__18WeaponIdleMatching -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the weapon-matching sub-state, flags the actor, sets the idle bit
 * and then begins the shared weapon idle state.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Begin__18ArenaAmoeboid_Roar.c.
 */

extern void Begin__10WeaponIdle(void *state);

struct WeaponMatchSub {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

struct WeaponMatchActor {
    unsigned char reserved_0[0x268];
    unsigned int field_268;
    unsigned char reserved_26c[0x368 - 0x26C];
    unsigned int field_368;
    unsigned char reserved_36c[0x371 - 0x36C];
    unsigned char field_371;
    unsigned char reserved_372[0x3B4 - 0x372];
    struct WeaponMatchSub *field_3b4;
};

struct WeaponMatchMachine {
    unsigned char reserved_0[0x10];
    struct WeaponMatchActor *actor;
};

struct WeaponMatchState {
    unsigned char reserved_0[0x4];
    struct WeaponMatchMachine *machine;
};

void Begin__18WeaponIdleMatching(struct WeaponMatchState *state)
{
    struct WeaponMatchActor *actor;

    actor = state->machine->actor;
    actor->field_3b4->field_45 = 0;
    actor->field_371 = 1;
    actor->field_268 = actor->field_268 | 1;
    actor->field_368 = 0;
    Begin__10WeaponIdle(state);
}
