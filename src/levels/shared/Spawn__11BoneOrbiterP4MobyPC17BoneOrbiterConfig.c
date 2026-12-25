/* Spawn__11BoneOrbiterP4MobyPC17BoneOrbiterConfig -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the orbiter on a moby: stores the config and the moby, calls a virtual
 * method, derives the cosine and sine of the angle between two cards and of the
 * turn per frame, and resets the angle, the age and the fade.
 * The result of the virtual method is not used.
 */

typedef struct Moby Moby;

typedef struct BoneOrbiterConfig {
    char pad_00[0x1C];
    unsigned int count;             /* 0x1C */
    float turnAngle;                /* 0x20 */
} BoneOrbiterConfig;

typedef struct BoneOrbiter BoneOrbiter;

typedef struct VMethod {
    short offset;                   /* 0x0 */
    short index;                    /* 0x2 */
    int (*call)(void *self, Moby *moby); /* 0x4 */
} VMethod;

struct BoneOrbiter {
    char pad_00[8];
    const VMethod *vtable;          /* 0x08 */
    const BoneOrbiterConfig *config; /* 0x0C */
    float spacingCos;               /* 0x10 */
    float spacingSin;               /* 0x14 */
    float sinAngle;                 /* 0x18 */
    float cosAngle;                 /* 0x1C */
    float turnSin;                  /* 0x20 */
    float turnCos;                  /* 0x24 */
    float age;                      /* 0x28 */
    float fade;                     /* 0x2C */
    Moby *moby;                     /* 0x30 */
};

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

void Spawn__11BoneOrbiterP4MobyPC17BoneOrbiterConfig(BoneOrbiter *self, Moby *moby, const BoneOrbiterConfig *config)
{
    float s;
    float c;

    self->config = config;
    self->moby = moby;
    self->vtable[3].call((char *)self + self->vtable[3].offset, moby);

    SinCos(6.2831855f / config->count, &s, &c);
    self->spacingCos = c;
    self->spacingSin = s;

    SinCos(config->turnAngle, &s, &c);
    self->turnCos = c;
    self->cosAngle = 1.0f;
    self->sinAngle = 0.0f;
    self->age = 0.0f;
    self->turnSin = s;
    self->fade = 0.0f;
}
