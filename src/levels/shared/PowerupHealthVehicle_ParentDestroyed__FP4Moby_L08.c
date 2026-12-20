/* PowerupHealthVehicle_ParentDestroyed__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the parent of the health powerup vehicle is destroyed: if no
 * player check passes, starts the bounce, then clears the record's timer word.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03BD08.c.
 */

struct PowerupMobyData {
    unsigned char pad_00[0x30];
    unsigned int field_30;      /* 0x30 */
};

struct PowerupMoby {
    unsigned char pad_00[0x54];
    struct PowerupMobyData *field_54;   /* 0x54 */
};

extern int PowerupHealthVehicle_CheckAllPlayers__FP4Moby(struct PowerupMoby *moby);
extern void PowerupHealthVehicle_InitBounce__FP4Moby(struct PowerupMoby *moby);

void PowerupHealthVehicle_ParentDestroyed__FP4Moby(struct PowerupMoby *moby)
{
    if (PowerupHealthVehicle_CheckAllPlayers__FP4Moby(moby) == 0) {
        PowerupHealthVehicle_InitBounce__FP4Moby(moby);
    }
    moby->field_54->field_30 = 0;
}
