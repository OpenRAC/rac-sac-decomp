/* WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the given weapon is the player's current weapon (and the player is
 * not in state 25), refreshes the group mask of each of its two weapon
 * objects for that weapon.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_023AB8.c.
 */

typedef struct WeaponObj {
    char pad00[0x74];
    unsigned short groupMask;  /* 0x74 */
} WeaponObj;

typedef struct PLAYER {
    char pad000[0x344];
    unsigned int currentWeapon;     /* 0x344 */
    char pad348[0x368 - 0x348];
    int state368;                   /* 0x368 */
    char pad36C[0x3B4 - 0x36C];
    WeaponObj *weapon3B4;           /* 0x3B4 */
    WeaponObj *weapon3B8;           /* 0x3B8 */
} PLAYER;

extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int weapon, int flags);

void WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(PLAYER *player, unsigned int weapon)
{
    unsigned int current = player->currentWeapon;

    if (current == weapon && player->state368 != 25) {
        if (player->weapon3B4 != 0) {
            WEAPON_GetGroupMask__FRUsUii(&player->weapon3B4->groupMask, current, -1);
            if (player->weapon3B8 != 0) {
                WEAPON_GetGroupMask__FRUsUii(&player->weapon3B8->groupMask, current, -1);
            }
        }
    }
}
