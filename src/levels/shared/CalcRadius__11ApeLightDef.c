/* CalcRadius__11ApeLightDef -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes how far a light reaches from its brightest colour component, its intensity and its three
 * attenuation factors, stores the distance as the radius of the light's sphere and rebuilds the
 * bounding box around that sphere. The third component is compared twice, as in the retail code. A
 * light without a linear and a quadratic factor keeps its radius.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAABox {
    u128 min;                               /* 0x00 */
    u128 max;                               /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x, y, z;                          /* 0x00 */
    float radius;                           /* 0x0C */
} ApeSphere;

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct ApeLightDef {
    char pad_00[0x10];
    ApeAABox bounds;                        /* 0x10 */
    ApeSphere sphere;                       /* 0x30 */
    char name[0x20];                        /* 0x40 */
    u32 ref_60;                             /* 0x60 */
    u32 ref_64;                             /* 0x64 */
    char pad_68[0x18];
    AVec3 colour;                           /* 0x80 */
    float intensity;                        /* 0x90 */
    float constantAtten;                    /* 0x94 */
    float linearAtten;                      /* 0x98 */
    float quadraticAtten;                   /* 0x9C */
} ApeLightDef;

extern ApeAABox *__8ApeAABoxRC9ApeSphere(ApeAABox *self, const ApeSphere *sphere);

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ float Select(float test, float a, float b)
{
    return test >= 0.0f ? a : b;
}

static __inline__ float Max(const float *a, const float *b)
{
    return Select(*a - *b, *a, *b);
}

static __inline__ float Square(float x)
{
    return x * x;
}

#define SET_RADIUS(self, value) \
    do { \
        float radius_ = (value); \
        ApeSphere *sphere_ = &(self)->sphere; \
\
        sphere_->radius = radius_; \
    } while (0)

static __inline__ void UpdateBounds(ApeLightDef *self)
{
    ApeAABox box;
    u128 min;
    u128 max;

    __8ApeAABoxRC9ApeSphere(&box, &self->sphere);
    min = box.min;
    max = box.max;
    self->bounds.min = min;
    self->bounds.max = max;
}

void CalcRadius__11ApeLightDef(ApeLightDef *self)
{
    float brightest;
    float range;

    brightest = Max(&self->colour.x, &self->colour.y);
    brightest = Max(&self->colour.z, &brightest);
    brightest = Max(&self->colour.z, &brightest);
    range = brightest * Square(self->intensity) * 4.0f - self->constantAtten;

    if (self->quadraticAtten == 0.0f) {
        if (self->linearAtten != 0.0f) {
            SET_RADIUS(self, range / self->linearAtten);
        }
    } else if (self->linearAtten != 0.0f) {
        float a = -self->linearAtten;
        float b = -self->quadraticAtten;
        float disc = b * b - a * (range * 4.0f);

        if (disc > 0.0f) {
            float radius = -b - EeSqrt(disc) * (a * 0.5f);

            SET_RADIUS(self, radius);
        }
    } else {
        SET_RADIUS(self, EeSqrt(range / self->quadraticAtten));
    }
    UpdateBounds(self);
}
