/* SimpleSpark_Update__FP13ParticleTypeC -- 1060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves one spark: advances its age and position, stretches its tail against its
 * direction, fades its color, and lets it burst into smaller sparks when it reaches
 * its floor height.
 * As in the retail code, the particle is tested for null before it is released although it was
 * used before, and the fade of a spark that burst is still advanced after its release.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SparkData {
    VEC3 velocity;                  /* 0x00 */
    float progress;                 /* 0x0C */
    float duration;                 /* 0x10 */
    float tail;                     /* 0x14 */
    float gravity;                  /* 0x18 */
    unsigned int startColor;        /* 0x1C */
    unsigned int endColor;          /* 0x20 */
    float floorY;                   /* 0x24 */
    float speed;                    /* 0x28 */
    float fade;                     /* 0x2C */
    float rate;                     /* 0x30 */
    unsigned char bursts;           /* 0x34 */
    unsigned char burstCount;       /* 0x35 */
    unsigned char group;            /* 0x36 */
} SparkData;

typedef struct ParticleTypeC {
    void (*update)(struct ParticleTypeC *self); /* 0x00 */
    char pad_04;
    unsigned char dead;             /* 0x05 */
    char pad_06[2];
    unsigned int color0;            /* 0x08 */
    VEC3 pos0;                      /* 0x0C */
    float width0;                   /* 0x18 */
    unsigned int color1;            /* 0x1C */
    VEC3 pos1;                      /* 0x20 */
    float width1;                   /* 0x2C */
    SparkData data;                 /* 0x30 */
} ParticleTypeC;

extern ParticleTypeC *g_part_updatingPar;
extern int rand(void);
extern float cosf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void PAR_UnitDestroy__FPv(void *unit);

extern void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(unsigned char group, const VEC4 *pos,
    const VEC4 *direction, float speed, float length, float width, unsigned int startColor,
    unsigned int endColor, float gravity, float duration, unsigned char bursts, float floorY,
    unsigned char burstCount, int lowResolution);

/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    if ((p) != 0) { \
        if ((p) == g_part_updatingPar) \
            g_part_updatingPar = 0; \
        else \
            PAR_UnitDestroy__FPv(p); \
        (p) = 0; \
    }

/* Gives the direction of a vector, or returns false when it is too short to have one. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *in)
{
    float length = in->x * in->x + in->y * in->y + in->z * in->z;
    float y, x, z;
    float scale;

    if (length < 1.0f / 1048576.0f)
        return 0;
    length = Sqrt(length);
    scale = 1.0f / length;
    y = in->y;
    x = in->x;
    z = in->z;
    out->x = scale * x;
    out->y = scale * y;
    out->z = scale * z;
    return 1;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void SetPosition(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
}

void SimpleSpark_Update__FP13ParticleTypeC(ParticleTypeC *self)
{
    SparkData *data = &self->data;
    VEC3 tail;

    if (self->dead)
        return;
    data->progress += 1.0f / 25.0f;
    if (data->progress >= data->duration) {
        DESTROY_PARTICLE(self);
        return;
    }
    AddTo(&self->pos0, &data->velocity);
    if (!Normalize(&tail, &data->velocity)) {
        DESTROY_PARTICLE(self);
        return;
    }
    ScaleBy(&tail, data->tail);
    Add(&self->pos1, &tail, &self->pos0);
    data->velocity.y -= data->gravity;
    self->color1 = self->color0;
    self->color0 = MU_LerpColor__FUiUif(data->startColor, data->endColor, data->fade);
    if (data->bursts && data->floorY >= self->pos0.y) {
        unsigned char i;

        for (i = 0; i < data->burstCount; i++) {
            VEC4 pos;
            VEC3 direction;

            SetPosition(&pos, self->pos0.x, data->floorY, self->pos0.z);
            RandomDirection(&direction);
            direction.y += 1.0f;
            SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(data->group, &pos, (VEC4 *)&direction, data->speed,
                data->tail * -0.15f, 0.02f, data->startColor, data->endColor, 0.0f, data->duration, 0, 0.0f, 0, 1);
        }
        self->dead = 1;
        DESTROY_PARTICLE(self);
    }
    data->fade += data->rate;
}
