/* NightWatchmanShared_TurnOffSpotlight__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts out the night watchman's spotlight, if it is lit.
 */

typedef struct Spotlight Spotlight;

typedef struct NightWatchmanState {
    char pad_00[0x2C];
    Spotlight *spotlight;           /* 0x2C */
    char pad_30[4];
    int litTime;                    /* 0x34 */
    char pad_38[0x40];
    unsigned char spotlightOn;      /* 0x78 */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    NightWatchmanState *state;      /* 0x58 */
} Moby;

extern void Spotlight_Destroy__FP9Spotlight(Spotlight *spotlight);

void NightWatchmanShared_TurnOffSpotlight__FP4Moby(Moby *self)
{
    NightWatchmanState *state = self->state;

    if (state->spotlightOn) {
        if (state->spotlight != 0) {
            Spotlight_Destroy__FP9Spotlight(state->spotlight);
            state->spotlight = 0;
        }
        state->spotlightOn = 0;
        state->litTime = 0;
    }
}
