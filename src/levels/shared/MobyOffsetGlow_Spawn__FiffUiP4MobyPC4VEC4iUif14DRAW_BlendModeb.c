/* MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a glow that follows a moby at an offset, starts at a random angle and
 * turns by the given one each frame; returns 0 when no particle is free.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct MobyOffsetGlow_Data {
    VEC3 offset;                    /* 0x00 */
    struct Moby *moby;              /* 0x0C */
    int field_10;                   /* 0x10 */
    float spinSin;                  /* 0x14 */
    float spinCos;                  /* 0x18 */
    float timeLeft;                 /* 0x1C */
    char pad_20[0xC];
    float growth;                   /* 0x2C */
} MobyOffsetGlow_Data;

typedef struct Particle {
    void (*update)(struct Particle *self); /* 0x00 */
    char pad_04[4];
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    float size;                     /* 0x18 */
    float sinA;                     /* 0x1C */
    float cosA;                     /* 0x20 */
    MobyOffsetGlow_Data data;       /* 0x24 */
} Particle;

extern int g_ParticleTextureHandles[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int system, int blend, unsigned short texture, int access, int resolution);
extern void MobyOffsetGlow_Update__FP8Particle(Particle *self);
extern void MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(Particle *self, MobyOffsetGlow_Data *data);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ void SetRotation(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);

    *sine = SineFromCosine(angle, c);
    *cosine = c;
}

static __inline__ void CopyXYZ(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

Particle *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(int system, float size, float spin,
    unsigned int color, struct Moby *moby, const VEC4 *offset, int arg6, unsigned int texture, float lifetime,
    int blend, int halfRes)
{
    Particle *particle =
        PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
            system, blend, g_ParticleTextureHandles[texture], 1, halfRes != 0);
    MobyOffsetGlow_Data *data;

    if (particle == 0)
        return 0;
    particle->color = color;
    particle->size = size;
    particle->update = MobyOffsetGlow_Update__FP8Particle;
    data = &particle->data;
    SetRotation(&particle->sinA, &particle->cosA, RandomRange(-3.1415927f, 3.1415927f));
    CopyXYZ(&data->offset, offset);
    data->moby = moby;
    data->field_10 = arg6;
    SetRotation(&data->spinSin, &data->spinCos, spin);
    data->timeLeft = lifetime;
    data->growth = 0.0f;
    MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(particle, data);
    return particle;
}
