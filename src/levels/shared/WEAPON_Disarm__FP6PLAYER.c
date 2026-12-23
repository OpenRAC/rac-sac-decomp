/* WEAPON_Disarm__FP6PLAYER -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the current weapon out of the player's hand and resets the weapon state.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x344];
    int state;                      /* 0x344 */
    int field_348;                  /* 0x348 */
    char pad_34C[0x18];
    int field_364;                  /* 0x364 */
    int field_368;                  /* 0x368 */
    char pad_36C[5];
    unsigned char gadgetInHand;     /* 0x371 */
    char pad_372[0x42];
    Moby *weaponMoby;               /* 0x3B4 */
} PLAYER;

extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);

void WEAPON_Disarm__FP6PLAYER(PLAYER *player)
{
    player->field_368 = 0;
    if (player->weaponMoby) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(player->weaponMoby, 1);
        player->weaponMoby = 0;
    }
    player->state = 0;
    player->field_348 = 0;
    player->field_364 = 0;
    player->gadgetInHand = 0;
}
