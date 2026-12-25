/* DanceSniper_Fire__FP4Mobyb -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the sniper fire: stops the aiming sound, removes the laser sight and
 * enters the firing mode, with the hit flag as its phase.
 */

typedef struct SniperState {
    char laser[0x50];               /* 0x00 */
    int sound;                      /* 0x50 */
} SniperState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    SniperState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern int G_invalidSoundHandle;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);

void DanceSniper_Fire__FP4Mobyb(Moby *self, int hit)
{
    SniperState *state = self->state;

    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
    PAR_DestroyGroup__FP9PAR_Group(state->laser);
    self->mode = 2;
    self->phase = hit;
    self->timer = 0.0f;
}
