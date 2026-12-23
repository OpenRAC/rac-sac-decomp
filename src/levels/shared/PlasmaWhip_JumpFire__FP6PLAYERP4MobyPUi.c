/* PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the plasma whip when the current weapon has ammo: writes 0x4A to *out
 * and takes one unit from the counter of gadget 7. Returns whether it fired.
 */

typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct GadgetData {
    char pad_00[0x60];
    int field_60;                   /* 0x60 */
} GadgetData;

extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(void *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

int PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *moby, unsigned int *out)
{
    GadgetData *data;

    if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player) == 0) {
        return 0;
    }
    *out = 0x4A;
    data = GADGET_GetData__FUi(7);
    data->field_60--;
    return 1;
}
