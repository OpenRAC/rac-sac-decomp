/* SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_ -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns one drifting spark sprite with a random rotation and returns it, or
 * returns 0 when no particle is free. The alpha of the colour divided by the
 * lifetime gives the fade rate.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0E3820.c.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct SparkMotion {
    VEC3 velocity;       /* 0x00 */
    float speed;         /* 0x0C */
    float lifetime;      /* 0x10 */
    float spinSine;      /* 0x14 */
    float spinCosine;    /* 0x18 */
    float drag;          /* 0x1C */
    float gravity;       /* 0x20 */
    float scale;         /* 0x24 */
    unsigned int color;  /* 0x28 */
    float fadeRate;      /* 0x2C */
    short texture;       /* 0x30 */
    unsigned char unk_32; /* 0x32 */
    unsigned char unk_33; /* 0x33 */
} SparkMotion;

typedef struct Particle {
    void (*update)(struct Particle *particle); /* 0x00 */
    short unk_04;                              /* 0x04 */
    short frame;                               /* 0x06 */
    unsigned int color;                        /* 0x08 */
    VEC3 position;                             /* 0x0C */
    float size;                                /* 0x18 */
    float sine;                                /* 0x1C */
    float cosine;                              /* 0x20 */
    SparkMotion motion;                        /* 0x24 */
} Particle;

extern int g_ParticleTextureHandles[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int system, int blend, unsigned short texture, int access, int resolution);
extern void SparkSprite_Update__FP8Particle(Particle *particle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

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

Particle *SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(
    unsigned int system, const VEC4 *position, const VEC4 *velocity, float size, float gravity, float speed,
    float lifetime, float angle, float drag, unsigned int color, float scale, int blend, unsigned int texture,
    int arg14, int halfRes, int frame, unsigned char arg17)
{
    Particle *particle =
        PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
            system, blend, g_ParticleTextureHandles[texture], 0, halfRes != 0);
    SparkMotion *motion;

    if (particle == 0)
        return 0;
    particle->size = size;
    particle->color = color;
    particle->update = SparkSprite_Update__FP8Particle;
    SetRotation(&particle->sine, &particle->cosine, RandomRange(-3.1415927f, 3.1415927f));
    particle->frame = frame;
    motion = &particle->motion;
    particle->position.x = position->x;
    particle->position.y = position->y;
    particle->position.z = position->z;
    CopyXYZ(&motion->velocity, velocity);
    motion->gravity = gravity;
    motion->speed = speed;
    motion->lifetime = lifetime;
    SetRotation(&motion->spinSine, &motion->spinCosine, angle);
    motion->drag = drag;
    motion->scale = scale;
    motion->texture = texture;
    motion->unk_32 = arg14;
    motion->unk_33 = arg17;
    motion->color = color;
    motion->fadeRate = (color >> 24) / lifetime;
    return particle;
}
