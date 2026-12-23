/* CHEAT_CanSelectWeapon__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player may change weapon: not while weapon switching is
 * cheated or faked and a weapon of type 2 is held.
 */

typedef struct PLAYER PLAYER;

typedef struct Weapon {
    int unk_00;                 /* 0x00 */
    int type;                   /* 0x04 */
} Weapon;

extern PLAYER *g_pActivePlayer;
extern unsigned char D_L01_00253EAC;
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern Weapon *WEAPON_GetCurrWeap__FP6PLAYER(PLAYER *player);

int CHEAT_CanSelectWeapon__Fv(void)
{
    int allowed = 0;
    int type = WEAPON_GetCurrWeap__FP6PLAYER(g_pActivePlayer)->type;

    if (!(CHEAT_IsActive__FUi(6) || D_L01_00253EAC) || type != 2) {
        allowed = 1;
    }
    return allowed;
}
