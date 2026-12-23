/* LevelMusic_UpdateMusicChannel__FP8MobyTypeUi -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the music moby with the highest priority for a channel and starts it when
 * it is not the current one, then maintains the channel's stream: clears it when
 * it has ended, lowers it while a voice-over plays and restarts looping music.
 */

typedef struct SoundStreamInstance {
    char pad_00[0xC];
    float volume;                   /* 0x0C */
    char pad_10[0xC];
    int flags;                      /* 0x1C */
} SoundStreamInstance;

typedef struct LevelMusicState {
    SoundStreamInstance *stream;    /* 0x00 */
    char pad_04[8];
    unsigned char finished;         /* 0x0C */
    unsigned char loop;             /* 0x0D */
    unsigned char ducked;           /* 0x0E */
    unsigned char field_0F;         /* 0x0F */
} LevelMusicState;

typedef struct LevelMusicParams {
    char pad_00[0x14];
    unsigned char priority;         /* 0x14 */
    char pad_15[3];
    unsigned int channel;           /* 0x18 */
} LevelMusicParams;

typedef struct Moby {
    char pad_00[0x54];
    LevelMusicParams *params;       /* 0x54 */
    LevelMusicState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern Moby *D_L01_0026C190[];
extern float D_L01_0026C2AC;

extern int LevelMusic_Update__FP4Moby(Moby *self);
extern void LevelMusic_Start__FP4Moby(Moby *self);
extern int LevelMusic_IsVOPlaying__Fv(void);
extern void GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(float volume);
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(SoundStreamInstance *stream, float time, float volume);
extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *stream);

void LevelMusic_UpdateMusicChannel__FP8MobyTypeUi(MobyType *type, unsigned int channel)
{
    Moby *best = 0;
    int bestPriority = -1;
    Moby *end = type->mobys + type->numMobys;
    Moby *moby;

    for (moby = type->mobys; moby != end; moby++) {
        if ((moby->flags & 7) == 1) {
            LevelMusicParams *params = moby->params;

            if (params->channel == channel && LevelMusic_Update__FP4Moby(moby)) {
                if (params->priority > bestPriority ||
                    (params->priority == bestPriority && best == D_L01_0026C190[channel])) {
                    bestPriority = params->priority;
                    best = moby;
                }
            }
        }
    }
    if (best != 0 && best != D_L01_0026C190[channel]) {
        LevelMusic_Start__FP4Moby(best);
    }
    if (D_L01_0026C190[channel] != 0) {
        LevelMusicState *state = D_L01_0026C190[channel]->state;

        if (state->stream != 0) {
            if (state->stream->flags & 8) {
                state->stream = 0;
                state->finished = 1;
                D_L01_0026C190[channel] = 0;
            } else if (!state->field_0F) {
                if (LevelMusic_IsVOPlaying__Fv()) {
                    if (!state->ducked) {
                        SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(state->stream, 1.0f, D_L01_0026C2AC);
                        state->ducked = 1;
                    }
                } else if (state->ducked) {
                    SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(state->stream, 1.0f, 1.0f);
                    state->ducked = 0;
                }
                if (channel == 0 && state->stream->volume < 0.99f) {
                    GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(state->stream->volume);
                }
            }
            if (state->stream != 0 && !SNDSTREAM_IsPlaying__FP19SoundStreamInstance(state->stream)) {
                if (state->loop) {
                    LevelMusic_Start__FP4Moby(D_L01_0026C190[channel]);
                }
            }
        }
    }
}
