/* PostAnimCallback__12TangleGrowthP4Moby -- 1952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the leaves and the dust of a growing tangle. For every whole step of its two
 * counters it picks a random place on the surface of the cylinder that the settings
 * describe (on the end or on the side), throws two leaves upward from there and lets out
 * dust; the steps of the running counter let out a second dust as well. Only growths of
 * shape one emit something. The retail code also has an empty case for shape zero, draws a
 * random number at the start that it does not use, and clears the place before it is set.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct TangleGrowthConfig {
    int unk_00;                             /* 0x00 */
    int shape;                              /* 0x04 */
    float radius;                           /* 0x08 */
    float height;                           /* 0x0C */
    int unk_10;                             /* 0x10 */
    float unk_14;                           /* 0x14 */
    float rate;                             /* 0x18 */
    float capShare;                         /* 0x1C, how often a place on the top is picked */
} TangleGrowthConfig;

typedef struct TangleGrowth {
    char pad_00[0xC];
    const TangleGrowthConfig *config;       /* 0x0C */
    MATRIX4 matrix;                         /* 0x10 */
    float startCount;                       /* 0x50 */
    float count;                            /* 0x54 */
} TangleGrowth;

typedef struct Confetti_ConeEmitter {
    VEC3 pos;                               /* 0x00 */
    float field_0C;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    VEC3 dir;                               /* 0x14 */
    float minCos;                           /* 0x20 */
    const void *config;                     /* 0x24 */
    const void *colors;                     /* 0x28 */
    int colorCount;                         /* 0x2C */
} Confetti_ConeEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    float speed;                            /* 0x10 */
    const void *config;                     /* 0x14 */
} DUST_SphereEmitter;

extern const VEC3 G_UpVector;
extern int D_L01_0026CF08;
extern Confetti_ConeEmitter D_L01_0026CF80;
extern int D_L01_0026CFB0;
extern DUST_SphereEmitter D_L01_0026CFB8;
extern int D_L01_0026CFD8;
extern DUST_SphereEmitter D_L01_0026CFE0;
extern int rand(void);
extern float floorf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);
extern void EmitParticles__FiPC20Confetti_ConeEmitteriff(int system, const Confetti_ConeEmitter *emitter, int count, float age, float ageStep);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float age, float ageStep);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC3 *out, const VEC4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void SubScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x -= v->x * scale;
    out->y -= v->y * scale;
    out->z -= v->z * scale;
}

/* A point at a distance from an axis. */
static __inline__ void PointOnCircle(VEC3 *out, const VEC4 *side, const VEC4 *axis, float angle, float radius)
{
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(out, (const VEC3 *)side, (const VEC3 *)axis, angle);
    Scale(out, radius);
}

/* A point one unit away from an axis, moved along it. */
static __inline__ void PointOnSide(VEC3 *out, const VEC4 *side, const VEC4 *axis, float angle, float along)
{
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(out, (const VEC3 *)side, (const VEC3 *)axis, angle);
    AddScaled(out, axis, along);
}

/* Picks a place on the end or on the side of the cylinder around the second axis. */
static __inline__ void RandomPlace(const TangleGrowth *self, VEC3 *place, float pick, float a, float b)
{
    *place = (VEC3) { 0.0f };
    if (pick < self->config->capShare) {
        float angle = a * 6.28318548f - 3.14159274f;
        float radius = Sqrt(b * self->config->radius * self->config->radius);

        PointOnCircle(place, &self->matrix.row[0], &self->matrix.row[1], angle, radius);
        AddScaled(place, &self->matrix.row[1], self->config->height * 0.5f);
        Add(place, &self->matrix.row[3]);
    } else {
        float along = a * self->config->height;

        PointOnSide(place, &self->matrix.row[0], &self->matrix.row[1], b * 6.28318548f - 3.14159274f, along);
        Add(place, &self->matrix.row[3]);
        SubScaled(place, &self->matrix.row[1], self->config->height * 0.5f);
    }
}

/* Throws two leaves upward from a place. */
static __inline__ void EmitLeaves(Confetti_ConeEmitter *emitter, const VEC3 *place)
{
    VEC3 *dir = &emitter->dir;
    const VEC3 *up;
    float age;

    Copy(&emitter->pos, place);
    up = &G_UpVector;
    age = 0.0f;
    Copy(dir, up);
    EmitParticles__FiPC20Confetti_ConeEmitteriff(D_L01_0026CF08, emitter, 2, age, age);
}

/* Emits the whole particles that are due and keeps the fraction for the next time. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *carry, float amount)
{
    float step = 1.0f / amount;
    float before = *carry;
    float total = before + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - before) * step, step);
        *carry = total - whole;
    } else {
        *carry = total;
    }
}

void PostAnimCallback__12TangleGrowthP4Moby(TangleGrowth *self, Moby *moby)
{
    VEC3 place;

    rand();
    switch (self->config->shape) {
    case 0:
        break;
    case 1:
        while (self->startCount > 1.0f) {
            float pick;
            float a;
            float b;
            float dust;

            self->startCount -= 1.0f;
            pick = rand();
            a = rand();
            b = rand() * 4.65661232e-10f;
            pick *= 4.65661232e-10f;
            a *= 4.65661232e-10f;
            RandomPlace(self, &place, pick, a, b);
            EmitLeaves(&D_L01_0026CF80, &place);
            Copy(&D_L01_0026CFB8.pos, &place);
            dust = 0.0f;
            EmitDust(D_L01_0026CFB0, &D_L01_0026CFB8, &dust, 1.0f);
        }
        self->count += self->config->rate;
        while (self->count > 1.0f) {
            float pick;
            float a;
            float b;
            float dust;
            float moreDust;

            self->count -= 1.0f;
            pick = rand();
            a = rand();
            b = rand();
            pick *= 4.65661232e-10f;
            a *= 4.65661232e-10f;
            b *= 4.65661232e-10f;
            RandomPlace(self, &place, pick, a, b);
            EmitLeaves(&D_L01_0026CF80, &place);
            Copy(&D_L01_0026CFB8.pos, &place);
            dust = 0.0f;
            EmitDust(D_L01_0026CFB0, &D_L01_0026CFB8, &dust, 1.0f);
            Copy(&D_L01_0026CFE0.pos, &place);
            moreDust = 0.0f;
            EmitDust(D_L01_0026CFD8, &D_L01_0026CFE0, &moreDust, 1.0f);
        }
        break;
    }
}
