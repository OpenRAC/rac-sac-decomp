/* Begin__18WeaponFireMatching -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the shared weapon fire state, then snaps the weapon sub-object's
 * animation to the fixed mode at zero time.
 */

extern void Begin__10WeaponFire(void *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(void *moby, unsigned int anim, float time);

struct WeaponFireActor {
    unsigned char reserved_0[0x3B4];
    void *field_3b4;
};

struct WeaponFireMachine {
    unsigned char reserved_0[0x10];
    struct WeaponFireActor *actor;
};

struct WeaponFireState {
    unsigned char reserved_0[0x4];
    struct WeaponFireMachine *machine;
};

void Begin__18WeaponFireMatching(struct WeaponFireState *state)
{
    struct WeaponFireActor *actor;

    Begin__10WeaponFire(state);
    actor = state->machine->actor;
    MOBY_SnapMobyAnim__FP4MobyUif(actor->field_3b4, 2, 0.0f);
}
