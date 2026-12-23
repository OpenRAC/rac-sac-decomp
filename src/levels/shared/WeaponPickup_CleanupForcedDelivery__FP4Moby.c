/* WeaponPickup_CleanupForcedDelivery__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the delivered weapon moby and marks the pickup as finished.
 */

struct Moby;

typedef struct WeaponPickupState {
    char pad_00[0x80];
    void (*savedPostAnim)(struct Moby *moby);   /* 0x80 */
    char pad_84[0x88 - 0x84];
    struct Moby *weapon;        /* 0x88 */
} WeaponPickupState;

typedef struct AnimData {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
} AnimData;

typedef struct Moby {
    char pad_00[0x48];
    AnimData *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    WeaponPickupState *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    int unk_70;                 /* 0x70 */
} Moby;

extern unsigned int D_L01_0026CB8C;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void WeaponPickup_CleanupForcedDelivery__FP4Moby(Moby *moby)
{
    WeaponPickupState *state = moby->state;

    moby->unk_70 = 0;
    if (state->weapon != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->weapon, 1, 1, 1);
        state->weapon = 0;
    }
    D_L01_0026CB8C = 0;
}
