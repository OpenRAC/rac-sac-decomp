/* PLAYER_GetBaseMeleeDamage__FP6PLAYER -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the damage of a blow of a player without a weapon: it grows with the health for the first two
 * heroes and is fixed for the others.
 *
 * The last two heroes have a case of their own each, with the same value. The retail code holds the value
 * once but tests for both numbers.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int hero;                               /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_000[0x278];
    float maxHealth;                        /* 0x278 */
    char pad_27C[0x2F8];
    PlayerInfo *info;                       /* 0x574 */
} PLAYER;

float PLAYER_GetBaseMeleeDamage__FP6PLAYER(PLAYER *player)
{
    switch (player->info->hero) {
    case 0:
        return player->maxHealth * 0.2f + 0.1f;
    case 1:
        return player->maxHealth * 0.13f + 0.06f;
    case 2:
        return 1.0f;
    case 3:
        return 1.0f;
    }
    return 0.0f;
}
