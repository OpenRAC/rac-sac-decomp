/* Begin__19WeaponPullOutSynced -- 52 bytes.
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

extern void Begin__13WeaponPullOut(struct WeaponState *self);

void Begin__19WeaponPullOutSynced(struct WeaponState *self)
{
    Begin__13WeaponPullOut(self);
    self->machine->transient->started = 1;
}
