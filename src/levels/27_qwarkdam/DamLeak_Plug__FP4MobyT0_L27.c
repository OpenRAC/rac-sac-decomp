/* DamLeak_Plug__FP4MobyT0 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the given moby holds the plug claim of a leak, drops the claim, sets the
 * health of the leak to its initial value again and adds it to the total of all
 * leaks.
 */

typedef struct LeakState {
    char pad_00[0x0C];
    float health;                   /* 0x0C */
    char pad_10[8];
    struct Moby *plugClaim;         /* 0x18 */
} LeakState;

typedef struct Moby {
    char pad_00[0x58];
    LeakState *state;               /* 0x58 */
} Moby;

/* Total health of all leaks. */
typedef struct LeakTotal {
    float health;                   /* 0x00 */
} LeakTotal;

extern int G_levelId;
extern LeakTotal D_L27_0020B924;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);

void DamLeak_Plug__FP4MobyT0(Moby *self, Moby *plugger)
{
    LeakState *state = self->state;

    if (state->plugClaim == plugger) {
        state->plugClaim = 0;
        state->health = ENEMYSTATS_GetHealth__FUiUib(0xDF5F3EBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        D_L27_0020B924.health += state->health;
    }
}
