/* SecurityLaserStatic_Goop__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shorts a fixed security laser out with goop: its door counts as open, the beam and
 * its hum stop, and the breaking sound plays.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct SecurityLaserStaticState {
    char pad_000[0xC];
    char beam[0x114];                /* 0x00C */
    unsigned int sound;             /* 0x120 */
} SecurityLaserStaticState;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const void *pos, float volume, float pitch,
                                                         int a, float b, float c, float d);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);

void SecurityLaserStatic_Goop__FP4Moby(Moby *self)
{
    SecurityLaserStaticState *state = self->state;

    self->drawFlags &= ~4;
    GLOBALVARS_SetDoorOpen__FUi(self->door);
    if (self->phase == 1)
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(state->beam);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = 0;
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x89EC6BAB, 0x953EC4EE, self->pos, 1.0f, 1.0f, 1,
                                                  1.0f, 1.0f, 1.0f);
    self->phase = 2;
}
