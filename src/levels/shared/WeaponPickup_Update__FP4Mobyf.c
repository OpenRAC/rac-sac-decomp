/* WeaponPickup_Update__FP4Mobyf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a weapon pickup for its current state.
 */

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
} Moby;

extern void WeaponPickup_UpdateWait__FP4Moby(Moby *moby);
extern void WeaponPickup_UpdateShowDelivery__FP4Moby(Moby *moby);
extern void WeaponPickup_UpdateWaitForPickup__FP4Moby(Moby *moby);
extern void WeaponPickup_UpdateShowReceive__FP4Moby(Moby *moby);
extern void WeaponPickup_UpdateJetBootsCutscene__FP4Moby(Moby *moby);

void WeaponPickup_Update__FP4Mobyf(Moby *moby, float dt)
{
    switch (moby->state) {
    case 0:
        WeaponPickup_UpdateWait__FP4Moby(moby);
        break;
    case 1:
        WeaponPickup_UpdateShowDelivery__FP4Moby(moby);
        break;
    case 2:
        WeaponPickup_UpdateWaitForPickup__FP4Moby(moby);
        break;
    case 3:
        WeaponPickup_UpdateShowReceive__FP4Moby(moby);
        break;
    case 4:
        WeaponPickup_UpdateJetBootsCutscene__FP4Moby(moby);
        break;
    }
}
