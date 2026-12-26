/* DopplegangerShot_Spawn__FP4MobyPC4VEC3T1 -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a doppleganger's shot: places it, starts its sound and light rays,
 * and fills its first frame with engine rings.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    char pad_40[0x18];
    struct DopplegangerShotState *state;    /* 0x58 */
} Moby;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct GodRay_Params {
    char pad_00[0x1C];
} GodRay_Params;

typedef struct EngineRing_Config {
    char pad_00[0xC];
    float interval;                 /* 0x0C */
} EngineRing_Config;

typedef struct AudioEventConfig {
    float volume;                   /* 0x00 */
    float pitch;                    /* 0x04 */
    float minDistance;              /* 0x08 */
    float maxDistance;              /* 0x0C */
    unsigned int sound;             /* 0x10 */
    unsigned char positional;       /* 0x14 */
} AudioEventConfig;

typedef struct DopplegangerShotState {
    Moby *owner;                    /* 0x00 */
    char pad_04[4];
    Line_Group rays[2];             /* 0x08 */
    float rayAngles[2];             /* 0xC8 */
    VEC3 tail;                      /* 0xD0 */
    unsigned int rayFrame;          /* 0xDC */
} DopplegangerShotState;

extern unsigned int g_frameCount;
extern AudioEventConfig D_L19_002BA958;
extern int D_L19_002776B0[2];
extern GodRay_Params D_L19_002BA8E8[2];
extern EngineRing_Config D_L19_002BA930;
extern unsigned int D_L19_002776A8;
extern unsigned int D_L19_002776AC;

extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int form);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float volume, float pitch, float minDistance, float maxDistance,
                                               const VEC3 *pos, unsigned int sound, int positional);
extern void GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(Line_Group *group, int texture, const VEC3 *from,
                                                                    const VEC3 *to, const GodRay_Params *params);
extern void EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(
    unsigned int system, const EngineRing_Config *config, const VEC3 *pos, void *matrix, Moby *moby, unsigned int texture,
    float time);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* out = base + direction * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void PlayEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->volume, config->pitch, config->minDistance, config->maxDistance, pos,
                                       config->sound, config->positional);
}

Moby *DopplegangerShot_Spawn__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *direction)
{
    Moby *shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9DD4D72A, 0, owner, 0);

    if (shot != 0) {
        DopplegangerShotState *state = shot->state;
        float time;

        state->owner = owner;
        CopyVector(&shot->pos, pos);
        AddScaled(&state->tail, &shot->pos, &shot->up, -2.5f);
        PlayEvent(&D_L19_002BA958, &shot->pos);
        state->rayFrame = g_frameCount + 3;
        {
            unsigned int i;

            for (i = 0; i < 2; i++)
                state->rayAngles[i] = RandomRange(-3.1415927f, 3.1415927f);
        }
        {
            unsigned int i;

            for (i = 0; i < 2; i++)
                GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(&state->rays[i], D_L19_002776B0[i], &state->tail,
                                                                        &shot->pos, &D_L19_002BA8E8[i]);
        }
        for (time = 0.0f; time < 1.0f; time += D_L19_002BA930.interval)
            EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(D_L19_002776A8, &D_L19_002BA930, &shot->pos, shot,
                                                                               shot, D_L19_002776AC, time);
    }
    return shot;
}
