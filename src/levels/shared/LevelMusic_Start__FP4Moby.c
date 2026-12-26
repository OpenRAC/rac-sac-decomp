/* LevelMusic_Start__FP4Moby -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the music of a music moby on its channel. When the music of the moby that has the channel
 * now is the same, its stream is taken over; other music is faded out first, and the new music
 * waits until it is silent. The music of the second channel is faded in, and the other effects
 * are turned down to its volume.
 * When the moby becomes the current one of its channel, its state is looked up if it has a music;
 * nothing reads the result, the state is looked up again behind it. The compiler removed the first
 * lookup. In the retail code it only shows in the register that holds the address of the channel's
 * entry for this store, that of a first argument. The test whether there is a moby at all
 * stands behind its first use, as in the retail code.
 */

typedef struct SoundStreamInstance {
    char pad_00[0xC];
    float volume;                   /* 0x0C */
} SoundStreamInstance;

typedef struct LevelMusicState {
    SoundStreamInstance *stream;    /* 0x00 */
    int *position;                  /* 0x04 */
    char pad_08[4];
    unsigned char finished;         /* 0x0C */
    unsigned char loop;             /* 0x0D */
    unsigned char ducked;           /* 0x0E */
} LevelMusicState;

typedef struct LevelMusicParams {
    int letter;                     /* 0x00 */
    char pad_04[0xC];
    int track;                      /* 0x10 */
    unsigned char priority;         /* 0x14 */
    char pad_15[3];
    unsigned int channel;           /* 0x18 */
    unsigned char volume;           /* 0x1C */
} LevelMusicParams;

typedef struct Moby {
    char pad_00[0x54];
    LevelMusicParams *params;       /* 0x54 */
    LevelMusicState *state;         /* 0x58 */
} Moby;

/* The moby that plays on every music channel. */
extern Moby *D_L01_0026C190[];
/* Set when a stream could not be started; no music starts after that. */
extern unsigned char D_L01_0026C2B0;
extern int G_levelId;
extern const char D_L01_002A8688[];

extern int SNDSTREAM_AnyLoadersActive__Fv(void);
extern int SNDSTREAM_IsFading__FP19SoundStreamInstance(SoundStreamInstance *stream);
extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *stream);
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(SoundStreamInstance *stream, float time, float volume);
extern SoundStreamInstance *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *position, float volume,
    int type);
extern void GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(float volume);
extern int sprintf(char *out, const char *format, ...);

/* Which kind of stream a channel plays, and how fast it is faded in. The retail code tests for the first
   channel too, although nothing is done for it. */
static __inline__ int GetStreamType(unsigned int channel, float *fadeTime)
{
    int type = 0;

    switch (channel) {
    case 0:
        break;
    case 1:
        type = 1;
        *fadeTime = 1.5f;
        break;
    }
    return type;
}

/* Makes a moby the current one of its channel. Returns its state, or null when it has no music. */
static __inline__ LevelMusicState *SetCurrent(Moby **current, Moby *moby)
{
    LevelMusicState *state = 0;

    if (moby != 0 && moby->params->track != 0)
        state = moby->state;
    *current = moby;
    return state;
}

void LevelMusic_Start__FP4Moby(Moby *self)
{
    char name[80];
    LevelMusicParams *params;
    LevelMusicState *state;
    unsigned int channel;
    float fadeTime;
    int type;

    if (SNDSTREAM_AnyLoadersActive__Fv()) {
        return;
    }
    params = self->params;
    channel = params->channel;
    if (D_L01_0026C190[channel] != 0 && self != D_L01_0026C190[channel]) {
        Moby *other = D_L01_0026C190[channel];
        LevelMusicState *otherState = other->state;

        if (params->letter == other->params->letter && params->track == other->params->track) {
            self->state->stream = otherState->stream;
            otherState->stream = 0;
            D_L01_0026C190[channel] = self;
            return;
        }
        if (otherState->stream != 0) {
            if (!SNDSTREAM_IsFading__FP19SoundStreamInstance(otherState->stream)) {
                SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(otherState->stream, 1.75f, 0.0f);
            }
            otherState->loop = 0;
            if (SNDSTREAM_IsPlaying__FP19SoundStreamInstance(otherState->stream)) {
                return;
            }
            otherState->stream = 0;
        }
    }
    state = SetCurrent(&D_L01_0026C190[channel], self);
    if (self == 0) {
        return;
    }
    state = self->state;
    if (params->track == 0) {
        return;
    }
    sprintf(name, D_L01_002A8688, G_levelId, (char)(params->letter + 'A'));
    fadeTime = 0.2f;
    type = GetStreamType(params->channel, &fadeTime);
    if (!D_L01_0026C2B0) {
        state->stream = SNDSTREAM_Play__FPCcPif11STREAM_TYPE(name, state->position, params->volume / 255.0f, type);
        if (state->stream == 0) {
            D_L01_0026C2B0 = 1;
        }
    }
    if (state->stream != 0) {
        GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(state->stream->volume);
        if (type == 1) {
            state->stream->volume = 0.0f;
            SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(state->stream, fadeTime, 1.0f);
        }
    } else {
        D_L01_0026C190[channel] = 0;
    }
    state->ducked = 0;
    state->loop = 1;
}
