/* Klunk_GetCurrentHPPercent__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the health Klunk has left as a fraction of the full health he has
 * in this level.
 */

typedef struct KlunkState {
    float health;                   /* 0x00 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x58];
    KlunkState *state;              /* 0x58 */
} Moby;

extern int G_levelId;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);

float Klunk_GetCurrentHPPercent__FP4Moby(Moby *self)
{
    float health = self->state->health;

    return health / ENEMYSTATS_GetHealth__FUiUib(0xDD406F08, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}
