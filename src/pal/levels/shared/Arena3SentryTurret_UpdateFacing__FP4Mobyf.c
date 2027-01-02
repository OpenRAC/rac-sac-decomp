/* Arena3SentryTurret_UpdateFacing__FP4Mobyf -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the turret towards its target angles, the pitch first and then the yaw. While it
 * still turns, the motor sound is started when it is not playing; in every other case the
 * sound is stopped. Returns whether both angles are reached.
 */

typedef struct TurretState {
    char pad_00[0x50];
    float yaw;                      /* 0x50 */
    float pitch;                    /* 0x54 */
    float targetYaw;                /* 0x58 */
    float targetPitch;              /* 0x5C */
    char pad_60[0xB4];
    unsigned int motorSound;        /* 0x114 */
} TurretState;

typedef struct Moby {
    char pad_00[0x58];
    TurretState *state;             /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L14_003D58A0;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);

#define DEGREES(x) ((x) * 3.14159265f / 180.0f)

int Arena3SentryTurret_UpdateFacing__FP4Mobyf(Moby *self, float dt)
{
    TurretState *state = self->state;
    int done = 1;

    if (state->pitch + DEGREES(90.0f) * (1.0f / 25.0f) < state->targetPitch) {
        state->pitch += DEGREES(90.0f) * (1.0f / 25.0f);
        done = 0;
    } else if (state->pitch - DEGREES(90.0f) * (1.0f / 25.0f) > state->targetPitch) {
        state->pitch -= DEGREES(90.0f) * (1.0f / 25.0f);
        done = 0;
    } else {
        state->pitch = state->targetPitch;
        if (state->yaw - DEGREES(30.0f) * (1.0f / 25.0f) > state->targetYaw) {
            state->yaw -= DEGREES(30.0f) * (1.0f / 25.0f);
            done = 0;
        } else if (state->yaw + DEGREES(30.0f) * (1.0f / 25.0f) < state->targetYaw) {
            state->yaw += DEGREES(30.0f) * (1.0f / 25.0f);
            done = 0;
        } else {
            state->yaw = state->targetYaw;
        }
    }
    if (!done && (!SOUND_IsHandleValid__FUi(state->motorSound) || SOUND_IsDone__FUi(state->motorSound))) {
        state->motorSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L14_003D58A0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        MOBY_StopSound__FUi(state->motorSound);
    }
    return done;
}
