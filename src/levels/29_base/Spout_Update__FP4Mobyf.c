/* Spout_Update__FP4Mobyf -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the cycle of a spout: idle, charging, then on, each for the time given in
 * its parameters.
 */

typedef struct SpoutParams {
    float idleTime;                 /* 0x00 */
    float chargeTime;               /* 0x04 */
    float onTime;                   /* 0x08 */
} SpoutParams;

typedef struct SpoutState {
    char pad_00[0x10];
    unsigned int sound;             /* 0x10 */
} SpoutState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SpoutParams *params;            /* 0x54 */
    SpoutState *state;              /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

enum { SPOUT_IDLE, SPOUT_CHARGING, SPOUT_ON };

extern SOUND_ASSET_HANDLE D_L29_003C4E80;
extern SOUND_ASSET_HANDLE D_L29_003C4E88;
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int attached,
    float range, unsigned char channel, int looped);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void Spout_DoEffectsCharging__FP4Moby(Moby *self);
extern void Spout_DoEffectsOn__FP4Moby(Moby *self);
extern void Spout_PushClank__FP4Moby(Moby *self);

void Spout_Update__FP4Mobyf(Moby *self, float dt)
{
    SpoutParams *params = self->params;
    SpoutState *state = self->state;

    self->timer -= dt;
    switch (self->mode) {
    case SPOUT_IDLE:
        if (self->timer <= 0.0f) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4E80, 1.0f,
                                                                  1.0f, 1, 1.0f, 0, 0);
            self->mode = SPOUT_CHARGING;
            self->timer = params->chargeTime;
        }
        break;
    case SPOUT_CHARGING:
        if (self->timer > 0.0f) {
            Spout_DoEffectsCharging__FP4Moby(self);
        } else {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L29_003C4E88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = SPOUT_ON;
            self->timer = params->onTime;
        }
        break;
    case SPOUT_ON:
        if (self->timer > 0.0f) {
            Spout_DoEffectsOn__FP4Moby(self);
            Spout_PushClank__FP4Moby(self);
        } else {
            MOBY_StopSound__FUi(state->sound);
            self->mode = SPOUT_IDLE;
            self->timer = params->idleTime;
        }
        break;
    }
}
