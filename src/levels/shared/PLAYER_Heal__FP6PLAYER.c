/* PLAYER_Heal__FP6PLAYER -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player a fifth of the maximum health back, up to that maximum.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_03C298.c.
 */
typedef struct PLAYER {
    char pad_000[0x274];
    float health;       /* 0x274 */
    float maxHealth;    /* 0x278 */
} PLAYER;

static __inline__ const float *Min(const float *a, const float *b)
{
    return (*b < *a) ? b : a;
}

void PLAYER_Heal__FP6PLAYER(PLAYER *self)
{
    float health = self->health + self->maxHealth * 0.2f;

    self->health = *Min(&self->maxHealth, &health);
}
