/* SecurityLaserSwinging_Goop__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shorts a swinging security laser out with goop: its door counts as open, the beam and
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SecurityLaserSwingingState {
    char pad_000[0x4];
    char beam[0x168];                /* 0x004 */
    unsigned int sound;             /* 0x16C */
} SecurityLaserSwingingState;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern SOUND_ASSET_HANDLE D_L01_003B0AA8;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                float volume, float pitch, int a,
                                                                float b, unsigned char c, int d);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);

void SecurityLaserSwinging_Goop__FP4Moby(Moby *self)
{
    SecurityLaserSwingingState *state;

    GLOBALVARS_SetDoorOpen__FUi(self->door);
    state = self->state;
    self->drawFlags &= ~4;
    if (self->mode == 1)
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(state->beam);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = 0;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0AA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    self->mode = 2;
}
