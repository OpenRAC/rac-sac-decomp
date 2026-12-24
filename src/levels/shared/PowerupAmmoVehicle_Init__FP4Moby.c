/* PowerupAmmoVehicle_Init__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the ammo pickup of a vehicle section and sends it to the active player.
 */

typedef unsigned int u32;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    void *state;                            /* 0x58 */
    char pad_5C[0xC];
    unsigned int unk_68;                    /* 0x68 */
} Moby;

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;

extern void *memset(void *dst, int value, u32 size);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern void PowerupAmmoVehicle_InitGoToPlayer__FP4MobyP6PLAYER(Moby *self, struct PLAYER *player);

int PowerupAmmoVehicle_Init__FP4Moby(Moby *self)
{
    self->phase = 3;
    memset(self->state, 0, 4);
    self->unk_68 = 0xFFFFFFFF;
    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    PowerupAmmoVehicle_InitGoToPlayer__FP4MobyP6PLAYER(self, g_pActivePlayer);
    return 1;
}
