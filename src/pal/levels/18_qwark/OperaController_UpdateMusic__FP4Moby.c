/* OperaController_UpdateMusic__FP4Moby -- 528 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps the music of the current verse of the opera: starts the verse's two streams,
 * fades from the first to the second, stops each when it is over and starts again
 * after a pause. A stream that fails to start does not hold the steps back: the reset to
 * step 0 is overwritten by the next step. Step 4 sets step 5 a second time after the
 * fade. The original code performs all of these stores.
 */

typedef struct SoundStreamInstance {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} SoundStreamInstance;

typedef struct MusicStream {
    SoundStreamInstance *instance;  /* 0x00 */
} MusicStream;

typedef struct ControllerState {
    char pad_00[0xC];
    unsigned int musicStep;         /* 0x0C */
    float musicPause;               /* 0x10 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;         /* 0x58 */
} Moby;

/* What belongs to one verse of the opera. */
typedef struct VerseInfo {
    int field_00;                   /* 0x00 */
    const char *introMusic;         /* 0x04 */
    const char *loopMusic;          /* 0x08 */
    char pad_0C[0x14];
} VerseInfo;

extern unsigned int D_L18_00214204;
extern MusicStream D_L18_00214208;
extern MusicStream D_L18_0021420C;
extern const VerseInfo D_L18_0024CBE8[];
extern const char D_L18_0024AC28[];

extern int GLOBALVARS_GetCurrentLanguage__Fv(void);
extern int sprintf(char *out, const char *format, ...);
extern SoundStreamInstance *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *status,
                                                                float volume, int type);
extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(SoundStreamInstance *instance);
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(SoundStreamInstance *instance,
                                                              float time, float volume);
extern int SNDSTREAM_IsFading__FP19SoundStreamInstance(SoundStreamInstance *instance);
extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *instance);

void OperaController_UpdateMusic__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    char name[256];

    if (D_L18_00214204 >= 5)
        return;
    switch (state->musicStep) {
    case 0:
        break;
    case 1:
        GLOBALVARS_GetCurrentLanguage__Fv();
        sprintf(name, D_L18_0024AC28, D_L18_0024CBE8[D_L18_00214204].introMusic);
        D_L18_00214208.instance = SNDSTREAM_Play__FPCcPif11STREAM_TYPE(name, 0, 1.0f, 3);
        if (D_L18_00214208.instance == 0) {
            state->musicStep = 0;
        }
        state->musicStep = 2;
        break;
    case 2:
        break;
    case 3:
        GLOBALVARS_GetCurrentLanguage__Fv();
        sprintf(name, D_L18_0024AC28, D_L18_0024CBE8[D_L18_00214204].loopMusic);
        D_L18_0021420C.instance = SNDSTREAM_Play__FPCcPif11STREAM_TYPE(name, 0, 1.0f, 4);
        if (D_L18_0021420C.instance == 0) {
            SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L18_00214208.instance);
            D_L18_00214208.instance = 0;
            state->musicStep = 0;
        }
        state->musicStep = 4;
        break;
    case 4:
        state->musicStep = 5;
        if (D_L18_0021420C.instance != 0 && (D_L18_0021420C.instance->flags & 0x10) == 0) {
            SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(D_L18_00214208.instance, 1.0f, 0.0f);
            state->musicStep = 5;
        }
        break;
    case 5:
        if (!SNDSTREAM_IsFading__FP19SoundStreamInstance(D_L18_00214208.instance)) {
            SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L18_00214208.instance);
            D_L18_00214208.instance = 0;
            state->musicStep = 6;
        }
        break;
    case 6:
        if (!SNDSTREAM_IsPlaying__FP19SoundStreamInstance(D_L18_0021420C.instance)) {
            SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L18_0021420C.instance);
            D_L18_0021420C.instance = 0;
            state->musicStep = 7;
            state->musicPause = 0.0f;
        }
        break;
    case 7:
        state->musicPause += 1.0f / 25.0f;
        if (state->musicPause >= 1.5f)
            state->musicStep = 0;
        break;
    }
}
