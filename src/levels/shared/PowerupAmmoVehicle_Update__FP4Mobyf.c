/* PowerupAmmoVehicle_Update__FP4Mobyf -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dispatches the powerup ammo vehicle's update on its state byte: state 3
 * goes to the move-to-player update, state 4 to the prompt update.
 */

struct PowerupAmmoVehicleMoby {
    unsigned char pad00[0x45];
    unsigned char state;        /* 0x45 */
};

extern void PowerupAmmoVehicle_UpdatePrompt__FP4Mobyf(void *self, float dt);
extern void PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby(void *self);

void PowerupAmmoVehicle_Update__FP4Mobyf(struct PowerupAmmoVehicleMoby *self, float dt)
{
    if (self->state != 3) {
        if (self->state == 4)
            PowerupAmmoVehicle_UpdatePrompt__FP4Mobyf(self, dt);
    } else {
        PowerupAmmoVehicle_UpdateGoToPlayer__FP4Moby(self);
    }
}
