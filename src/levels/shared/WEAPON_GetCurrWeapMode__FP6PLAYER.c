/* WEAPON_GetCurrWeapMode__FP6PLAYER -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the mode of the weapon the player holds, or 0 when he holds none or
 * it has no data definition.
 */

typedef struct GADGETDEF_s {
    char pad_00[0x38];
    int mode; /* 0x38 */
} GADGETDEF_s;

typedef struct PLAYER {
    char pad_000[0x344];
    unsigned int weapon; /* 0x344 */
} PLAYER;

extern GADGETDEF_s *GADGET_GetDataDef__FUi(unsigned int index);

int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player)
{
    GADGETDEF_s *def;

    if (player->weapon == 0)
        return 0;
    def = GADGET_GetDataDef__FUi(player->weapon);
    if (def != 0)
        return def->mode;
    else
        return 0;
}
