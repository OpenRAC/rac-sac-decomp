/* GCP_Kill__FP6PLAYER13PLR_KILL_TYPE -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the player's health and the float at 0xADC and enters state 5, unless
 * the player is already in that state. The kill type is not used.
 */

typedef struct PLAYER {
    char pad_000[0x274];
    float health;                   /* 0x274 */
    char pad_278[0xADC - 0x278];
    float unk_ADC;                  /* 0xADC */
} PLAYER;

extern int GCP_GetState__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_SetState__FP16GiantClankPlayer11GCP_StateID(PLAYER *self, int state);

void GCP_Kill__FP6PLAYER13PLR_KILL_TYPE(PLAYER *self, int killType)
{
    if (GCP_GetState__FP16GiantClankPlayer(self) != 5) {
        self->unk_ADC = 0.0f;
        self->health = 0.0f;
        GCP_SetState__FP16GiantClankPlayer11GCP_StateID(self, 5);
    }
}
