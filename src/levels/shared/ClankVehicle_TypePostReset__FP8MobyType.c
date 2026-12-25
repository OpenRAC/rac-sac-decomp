/* ClankVehicle_TypePostReset__FP8MobyType -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player full health after a reset.
 */

typedef struct MobyType MobyType;

typedef struct PLAYER {
    char pad_000[0x274];
    float health;                   /* 0x274 */
    float maxHealth;                /* 0x278 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

void ClankVehicle_TypePostReset__FP8MobyType(MobyType *type)
{
    g_pActivePlayer->maxHealth = g_pActivePlayer->health = 100.0f;
}
