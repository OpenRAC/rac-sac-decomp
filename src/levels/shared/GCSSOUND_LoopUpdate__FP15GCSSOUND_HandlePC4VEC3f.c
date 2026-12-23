/* GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the volume of a looping sound towards the wanted one and updates its
 * position; stops the sound once it is inaudible and starts it when needed.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    unsigned int sound;     /* 0x08 */
    int source;             /* 0x0C, index of the source configuration */
} GCSSOUND_Handle;

typedef struct {
    unsigned int soundId;   /* 0x00 */
    float field_04;         /* 0x04 */
    float field_08;         /* 0x08 */
    float field_0C;         /* 0x0C */
    float field_10;         /* 0x10 */
    char pad_14[8];
    float fadeIn;           /* 0x1C, largest volume rise per update */
    float fadeOut;          /* 0x20, largest volume fall per update */
    char pad_24[4];
    float loopVolume;       /* 0x28 */
} GCSSOUND_SourceConfig;    /* 0x2C */

extern GCSSOUND_SourceConfig g_gcssound_sourceConfig[];

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern float SOUND_GetVolume__FUi(unsigned int handle);
extern void SOUND_SetVolume__FUif(unsigned int handle, float volume);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(int source, const VEC3 *pos, GCSSOUND_Handle *handle, float a, float b, float volume, float d);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

void GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *handle, const VEC3 *pos, float volume)
{
    float target = volume * g_gcssound_sourceConfig[handle->source].loopVolume;

    if (SOUND_IsHandleValid__FUi(handle->sound)) {
        float current = SOUND_GetVolume__FUi(handle->sound);

        if (target < current) {
            float lower = current - g_gcssound_sourceConfig[handle->source].fadeOut;
            float silence = 0.0f;

            current = *Max(&lower, &silence);
        } else {
            float higher = current + g_gcssound_sourceConfig[handle->source].fadeIn;

            current = *Min(&higher, &target);
        }
        if (current <= 0.015625f) {
            GCSSOUND_Stop__FP15GCSSOUND_Handle(handle);
        } else {
            SOUND_SetVolume__FUif(handle->sound, current);
            SOUND_SetPosition__FUiPC4VEC3(handle->sound, pos);
        }
    } else if (target > 0.015625f) {
        const GCSSOUND_SourceConfig *config = &g_gcssound_sourceConfig[handle->source];
        float start = volume * config->loopVolume;

        GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(handle->source, pos, handle,
            config->field_0C, config->field_10,
            *Min(&g_gcssound_sourceConfig[handle->source].fadeIn, &start), config->field_08);
    }
}
