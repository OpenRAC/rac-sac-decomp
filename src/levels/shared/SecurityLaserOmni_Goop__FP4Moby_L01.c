/* SecurityLaserOmni_Goop__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the laser down for good: opens its door, stops its beams and sound and plays the break sound.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct SecurityLaserBeam {
    char pad_000[0x130];
} SecurityLaserBeam;

typedef struct SecurityLaserOmniState {
    int unk_00;                 /* 0x00 */
    SecurityLaserBeam *beams;   /* 0x04 */
    int numBeams;               /* 0x08 */
    char pad_0C[0xC];
    unsigned int sound;         /* 0x18 */
} SecurityLaserOmniState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    SecurityLaserOmniState *state; /* 0x58 */
    unsigned int door;          /* 0x5C */
    char pad_60[0x14];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

extern int G_invalidSoundHandle;
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);
extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(SecurityLaserBeam *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0,
                                                         float f1, int flag, float f2, float f3, float f4);

void SecurityLaserOmni_Goop__FP4Moby(Moby *self)
{
    SecurityLaserOmniState *state = self->state;
    int i;

    self->drawFlags &= ~4;
    GLOBALVARS_SetDoorOpen__FUi(self->door);
    if (self->phase == 1) {
        for (i = 0; i < state->numBeams; i++) {
            SecurityLaserBeam_Stop__FP17SecurityLaserBeam(&state->beams[i]);
        }
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 0);
            state->sound = G_invalidSoundHandle;
        }
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x89EC6BAB, 0x953EC4EE, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    self->phase = 2;
}
