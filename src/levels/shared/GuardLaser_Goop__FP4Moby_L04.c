/* GuardLaser_Goop__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Disables a guard laser that was hit by goop: stops its beam and its hum,
 * plays the goop sound and does the same to the partner laser.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct GuardLaserParams {
    char pad_00[0x20];
    struct Moby *partner;                   /* 0x20 */
} GuardLaserParams;

typedef struct GuardLaserState {
    int unk_00;
    char beam[0x134];                       /* 0x04 */
    unsigned int sound;                     /* 0x138 */
    char pad_13C[8];
    unsigned char beamStopped;              /* 0x144 */
} GuardLaserState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    GuardLaserParams *params;               /* 0x54 */
    GuardLaserState *state;                 /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

void GuardLaser_Goop__FP4Moby(Moby *moby)
{
    GuardLaserParams *params = moby->params;
    GuardLaserState *state = moby->state;

    if (moby->mode == 2) {
        return;
    }
    moby->drawFlags &= ~4;
    if (!state->beamStopped) {
        state->beamStopped = 1;
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(state->beam);
    }
    moby->mode = 2;
    SOUND_StopPositionalSound__FUib(state->sound, 0);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x89EC6BAB, 0x953EC4EE, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    if (params->partner != 0) {
        GuardLaser_Goop__FP4Moby(params->partner);
    }
}
