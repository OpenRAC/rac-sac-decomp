/* SwitchToFire__7FireGun -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the firing phase and starts the projectile attack.
 */

typedef struct FireGunData {
    char pad_00[0x4];
    int phase; /* 0x04 */
    float timer; /* 0x08 */
} FireGunData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    FireGunData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

extern void Begin__19BasicFireProjectile(FireGun *self);

void SwitchToFire__7FireGun(FireGun *self)
{
    self->machine->data->phase = 1;
    Begin__19BasicFireProjectile(self);
}
