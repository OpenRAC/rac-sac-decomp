/* GCSSOUND_EmitterUpdate__Fv -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages every active sound emitter by one frame, removes the expired ones and
 * plays the next sound of those whose random interval has elapsed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GCSSOUND_Handle GCSSOUND_Handle;

typedef struct GCSSOUND_EmitterConfig {
    float delay;       /* 0x00 */
    float duration;    /* 0x04 */
    float intervalMin; /* 0x08 */
    float intervalMax; /* 0x0C */
    float scaleMin;    /* 0x10 */
    float scaleMax;    /* 0x14 */
    float startValue;  /* 0x18 */
    float endValue;    /* 0x1C */
    float field_20;    /* 0x20 */
    float field_24;    /* 0x24 */
    int source;        /* 0x28 */
} GCSSOUND_EmitterConfig;

typedef struct GCSSOUND_Emitter {
    const GCSSOUND_EmitterConfig *config; /* 0x00 */
    VEC3 pos;                             /* 0x04 */
    float time;                           /* 0x10 */
    float nextTime;                       /* 0x14 */
} GCSSOUND_Emitter;

typedef struct GCSSOUND_SourceConfig {
    char pad_00[0x8];
    float field_08; /* 0x08 */
    char pad_0C[0x20];
} GCSSOUND_SourceConfig;

struct Table {
    char pad_000[0x548];
    GCSSOUND_Emitter emitters[64]; /* 0x548 */
    int emitterCount;              /* 0xB48 */
};

extern struct Table g_gcssound;
extern const GCSSOUND_SourceConfig g_gcssound_sourceConfig[];

extern int rand(void);
extern int GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(
    int source, const VEC3 *pos, GCSSOUND_Handle *handle, float a, float b, float c, float d);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void GCSSOUND_EmitterUpdate__Fv(void)
{
    GCSSOUND_Emitter *emitter = g_gcssound.emitters;
    GCSSOUND_Emitter *end = emitter + g_gcssound.emitterCount;

    while (emitter != end) {
        const GCSSOUND_EmitterConfig *config = emitter->config;
        float time = emitter->time + 1.0f;

        if (time > config->duration) {
            end--;
            *emitter = *end;
        } else {
            emitter->time = time;
            if (time >= emitter->nextTime) {
                const GCSSOUND_SourceConfig *source = &g_gcssound_sourceConfig[config->source];
                float value = Lerp(config->startValue, config->endValue, time / config->duration);
                float scale = RandomRange(config->scaleMin, config->scaleMax);

                GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(
                    config->source, &emitter->pos, 0, config->field_20, config->field_24, value,
                    source->field_08 * scale);
                emitter->nextTime += RandomRange(config->intervalMin, config->intervalMax);
            }
            emitter++;
        }
    }
    g_gcssound.emitterCount = end - g_gcssound.emitters;
}
