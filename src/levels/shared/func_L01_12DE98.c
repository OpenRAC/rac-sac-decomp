/* func_L01_12DE98 -- 1136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a spark that floats around an object, starting at a random angle and a random
 * place near its center after a delay. The two functions after it are update callbacks:
 * one only releases its particle when the owner goes away; the other also restarts the
 * spark when its life is over, fades it out, turns it and lifts it.
 *
 * As in the retail code, the start position is written twice, first as the center and then
 * as the random place, and the fourth parameter is not read. The spark's callback clears
 * the hidden flag after a test that found it clear, and both callbacks compare the
 * particle with null after they have read from it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/04_metalis/LEVEL_04_07AAC0.c.
 */

typedef struct Particle Particle;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SparkSettings {
    unsigned int color;             /* 0x00 */
    float radius;                   /* 0x04 */
    char pad_08[8];
    float rise;                     /* 0x10 */
    char pad_14[4];
    float size;                     /* 0x18 */
    float lifeTime;                 /* 0x1C */
} SparkSettings;

typedef struct Orbit {
    Moby *owner;                    /* 0x00 */
    VEC3 center;                    /* 0x04 */
    unsigned int delay;             /* 0x10 */
    unsigned int age;               /* 0x14 */
    const SparkSettings *settings;  /* 0x18 */
} Orbit;

struct Particle {
    void (*update)(Particle *self); /* 0x00 */
    unsigned char hidden;           /* 0x04 */
    char pad_05[3];
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    float size;                     /* 0x18 */
    float sine;                     /* 0x1C */
    float cosine;                   /* 0x20 */
    Orbit orbit;                    /* 0x24 */
};

typedef struct AttachedParticle {
    char pad_00[0x30];
    Moby *owner;                    /* 0x30 */
} AttachedParticle;

typedef struct UpdatingParticle {
    void *particle;                 /* 0x00 */
} UpdatingParticle;

extern UpdatingParticle g_part_updatingPar;
extern unsigned short D_L01_00325618;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void PAR_UnitDestroy__FPv(void *p);
extern Particle *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short texture, int access, int resolution);
extern void func_L01_12E308(VEC3 *out, const VEC3 *center, float radius);
extern void func_L01_12E400(Particle *self);
extern void D_L01_0012E090(Particle *self);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float GetSine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetAngle(Particle *self, float angle)
{
    float cosine = cosf(angle);

    self->sine = GetSine(angle, cosine);
    self->cosine = cosine;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void InitOrbit(Particle *self, Moby *owner, const VEC3 *center, unsigned int delay,
    const SparkSettings *settings)
{
    Orbit *orbit = &self->orbit;

    orbit->delay = delay;
    orbit->age = 0;
    orbit->owner = owner;
    orbit->settings = settings;
    Copy(&orbit->center, center);
    func_L01_12E308(&self->pos, &orbit->center, orbit->settings->radius);
}

static __inline__ void Release(void *particle)
{
    if (particle != 0) {
        if (particle == g_part_updatingPar.particle)
            g_part_updatingPar.particle = 0;
        else
            PAR_UnitDestroy__FPv(particle);
    }
}

static __inline__ float GetAlpha(unsigned int color)
{
    return color >> 24;
}

static __inline__ unsigned int SetAlpha(unsigned int color, float alpha)
{
    return (fptoui(alpha) << 24) | (color & 0xFFFFFF);
}

static __inline__ void Rotate(Particle *self, float sine, float cosine)
{
    float y = self->cosine * cosine - self->sine * sine;
    float x = self->sine * cosine + self->cosine * sine;

    self->sine = x;
    self->cosine = y;
}

void func_L01_12DE98(Moby *owner, const SparkSettings *settings, const VEC3 *center, int unused, unsigned int delay)
{
    Particle *self = PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
        1, 3, D_L01_00325618, 0, 0);

    if (self != 0) {
        self->update = D_L01_0012E090;
        self->size = settings->size;
        self->color = settings->color;
        SetAngle(self, RandomFloat(-3.1415927f, 3.1415927f));
        Copy(&self->pos, center);
        InitOrbit(self, owner, center, delay, settings);
    }
}

void func_L01_12E040(AttachedParticle *self)
{
    if (self->owner->flags & 0x16)
        Release(self);
}

void D_L01_0012E090(Particle *self)
{
    Orbit *orbit = &self->orbit;

    if (orbit->owner->flags & 0x16) {
        Release(self);
        return;
    }
    if (orbit->delay != 0)
        orbit->delay--;
    if (self->hidden || orbit->delay != 0)
        return;
    self->hidden = 0;
    orbit->age++;
    if (orbit->age > orbit->settings->lifeTime)
        func_L01_12E400(self);
    if (orbit->settings->lifeTime - orbit->age < 10.0f) {
        float alpha = GetAlpha(self->color) - 10.0f;

        if (alpha < 0.0f)
            alpha = 0.0f;
        self->color = SetAlpha(self->color, alpha);
    }
    Rotate(self, 0.19867f, 0.98007f);
    self->pos.y += orbit->settings->rise + orbit->age * 0.001f;
}
