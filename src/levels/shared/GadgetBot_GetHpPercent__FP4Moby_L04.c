/* GadgetBot_GetHpPercent__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the health of a bot as a fraction of the maximum.
 */

typedef struct GadgetBotState {
    char pad_000[0x210];
    float health; /* 0x210 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
} Moby;

extern float GadgetBot_GetMaxHp__Fv(void);

float GadgetBot_GetHpPercent__FP4Moby(Moby *self)
{
    GadgetBotState *state = self->state;

    return state->health / GadgetBot_GetMaxHp__Fv();
}
