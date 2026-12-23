/* Begin__16WeaponFireSynced -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the base state, then sets the flag kept in the machine's transient
 * data.
 */

struct SyncedTransientData {
    unsigned char started;          /* 0x00 */
};

struct WeaponMachine {
    char pad_00[0x0C];
    struct SyncedTransientData *transient;  /* 0x0C */
};

struct WeaponState {
    char pad_00[4];
    struct WeaponMachine *machine;  /* 0x04 */
};

extern void Begin__10WeaponFire(struct WeaponState *self);

void Begin__16WeaponFireSynced(struct WeaponState *self)
{
    Begin__10WeaponFire(self);
    self->machine->transient->started = 1;
}
