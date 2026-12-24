/* CardWeaponEvent2_Term__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the weapon event: destroys its prop and sets the first two diagonal
 * elements of the Russian's matrix back to one.
 */

typedef struct EventState {
    struct Moby *prop; /* 0x00 */
} EventState;

typedef struct Moby {
    float matrix[4][4]; /* 0x00 */
    char pad_40[0x18];
    EventState *state; /* 0x58 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);

void CardWeaponEvent2_Term__FP4Moby(Moby *self)
{
    EventState *state = self->state;

    if (state->prop != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->prop, 1, 1, 1);
    }
    ArabRussian_RussianGetInstance__Fv()->matrix[1][1] = 1.0f;
    ArabRussian_RussianGetInstance__Fv()->matrix[0][0] = 1.0f;
}
