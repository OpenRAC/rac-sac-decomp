/* GCSSOUND_LoopFaderUpdate__FP15GCSSOUND_HandlePC4VEC3f -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the volume of a looping sound one fade step towards the wanted level,
 * following the given position. The sound is started when it should be heard
 * and stopped when it has faded out.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;         /* 0x08 */
    int source;                 /* 0x0C */
} GCSSOUND_Handle;

typedef struct GCSSOUND_SourceConfig {
    char pad_00[8];
    float unk_08;               /* 0x08 */
    float unk_0C;               /* 0x0C */
    float unk_10;               /* 0x10 */
    char pad_14[8];
    float fadeInStep;           /* 0x1C */
    float fadeOutStep;          /* 0x20 */
    char pad_24[4];
    float volume;               /* 0x28 */
} GCSSOUND_SourceConfig;

extern const GCSSOUND_SourceConfig g_gcssound_sourceConfig[];

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetVolume__FUif(unsigned int sound, float volume);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int sound, const VEC3 *pos);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern int GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(int source, const VEC3 *pos, GCSSOUND_Handle *handle, float a, float b, float volume, float c);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void GCSSOUND_LoopFaderUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *handle, const VEC3 *pos, float level)
{
    if (SOUND_IsHandleValid__FUi(handle->sound)) {
        float target = level * g_gcssound_sourceConfig[handle->source].volume;
        float volume = SOUND_GetVolume__FUi(handle->sound);

        if (target < volume) {
            float lowered = volume - g_gcssound_sourceConfig[handle->source].fadeOutStep;
            float silence = 0.0f;

            volume = *Max(&lowered, &silence);
        } else {
            float raised = volume + g_gcssound_sourceConfig[handle->source].fadeInStep;

            volume = *Min(&raised, &target);
        }
        if (volume <= 0.015625f) {
            GCSSOUND_Stop__FP15GCSSOUND_Handle(handle);
        } else {
            SOUND_SetVolume__FUif(handle->sound, volume);
            SOUND_SetPosition__FUiPC4VEC3(handle->sound, pos);
        }
    } else if (level > 0.015625f) {
        const GCSSOUND_SourceConfig *config = &g_gcssound_sourceConfig[handle->source];
        float target = level * config->volume;

        GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(handle->source, pos, handle, config->unk_0C, config->unk_10,
            *Min(&g_gcssound_sourceConfig[handle->source].fadeInStep, &target), config->unk_08);
    }
}
