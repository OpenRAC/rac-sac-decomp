/* GadgetBotWheel_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the wheel's support moby, takes its box out of the bots' navigation
 * avoid collection and stops its rolling sound.
 */

typedef struct Moby Moby;

typedef struct NavAvoid {
    char pad_00[0x84];
} NavAvoid;

typedef struct WheelState {
    char pad_00[0x10];
    Moby *support;              /* 0x10 */
    NavAvoid avoid;             /* 0x14 */
    char pad_98[8];
    unsigned int sound;         /* 0xA0 */
    unsigned char avoidAdded;   /* 0xA4 */
} WheelState;

struct Moby {
    char pad_00[0x58];
    WheelState *state;          /* 0x58 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *GadgetBotController_GetNavAvoids__Fv(void);
extern void TriggerCollection_Remove__FP4MobyP7Trigger(Moby *collection, NavAvoid *trigger);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void GadgetBotWheel_Term__FP4Moby(Moby *self)
{
    WheelState *state = self->state;

    if (state->support != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->support, 1, 1, 1);
        state->support = 0;
    }
    if (state->avoidAdded) {
        Moby *avoids = GadgetBotController_GetNavAvoids__Fv();

        if (avoids != 0) {
            TriggerCollection_Remove__FP4MobyP7Trigger(avoids, &state->avoid);
        }
    }
    if (state->sound != 0) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = 0;
    }
}
