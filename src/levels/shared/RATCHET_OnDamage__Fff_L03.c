/* RATCHET_OnDamage__Fff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In level 21 a hit makes the arena enemies fling suds, and also a towel once
 * the player's health falls below two thirds of its maximum.
 * The second parameter is not used.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x274 - 0x264];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;

extern void Arena4_EnemyFlingSudz__FP4Moby(Moby *target);
extern void Arena4_EnemyFlingTowel__FP4Moby(Moby *target);

void RATCHET_OnDamage__Fff(float damage, float unused)
{
    PLAYER *player = g_pActivePlayer;

    if (G_levelId == 21) {
        Arena4_EnemyFlingSudz__FP4Moby(player->moby);
        if (player->health - damage < player->maxHealth * 0.6666f) {
            Arena4_EnemyFlingTowel__FP4Moby(player->moby);
        }
    }
}
