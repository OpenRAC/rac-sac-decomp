/* PowerupAmmo_Update__FP4Mobyf -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates an ammunition pickup for its current state.
 */

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
} Moby;

extern int D_L01_0026C724;
extern void PowerupAmmo_InitBounce__FP4Mobyb(Moby *moby, int first);
extern void PowerupAmmo_UpdateOnGround__FP4Moby(Moby *moby);
extern void PowerupAmmo_UpdateBounce__FP4Moby(Moby *moby);
extern void PowerupAmmo_UpdatePrompt__FP4Mobyf(Moby *moby, float dt);
extern void PowerupAmmo_UpdateGoToPlayer__FP4Moby(Moby *moby);

void PowerupAmmo_Update__FP4Mobyf(Moby *moby, float dt)
{
    switch (moby->state) {
    case 0:
        D_L01_0026C724++;
        PowerupAmmo_InitBounce__FP4Mobyb(moby, 1);
        break;
    case 2:
        PowerupAmmo_UpdateOnGround__FP4Moby(moby);
        break;
    case 1:
        PowerupAmmo_UpdateBounce__FP4Moby(moby);
        break;
    case 4:
        PowerupAmmo_UpdatePrompt__FP4Mobyf(moby, dt);
        break;
    case 3:
        PowerupAmmo_UpdateGoToPlayer__FP4Moby(moby);
        break;
    }
}
