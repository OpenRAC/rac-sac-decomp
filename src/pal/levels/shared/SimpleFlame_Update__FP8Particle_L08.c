/* SimpleFlame_Update__FP8Particle -- 416 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves, turns, shrinks and fades a flame for a frame, relative to its parent if it has one, and frees it
 * when its life runs out.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

/* The motion of a flame, kept behind the drawn part of the particle. */
typedef struct FlameMotion {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float life;                             /* 0x18 */
    int unk_1C;
    float stepSin;                          /* 0x20 */
    float stepCos;                          /* 0x24 */
    int startAlpha;                         /* 0x28 */
    int endAlpha;                           /* 0x2C */
    float shrink;                           /* 0x30 */
    const MATRIX4 *parent;                  /* 0x34 */
    float fade;                             /* 0x38 */
    float fadeStep;                         /* 0x3C */
} FlameMotion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sinA;                             /* 0x1C */
    float cosA;                             /* 0x20 */
    FlameMotion motion;                     /* 0x24 */
} Particle;

typedef struct UpdatingParticle {
    void *particle;                         /* 0x00 */
} UpdatingParticle;

extern UpdatingParticle g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

/* The larger of two values, by reference. */
static __inline__ const float *MaxRef(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Takes an amount from a value, down to zero. */
static __inline__ void Shrink(float *value, float amount)
{
    float zero;

    *value -= amount;
    zero = 0.0f;
    *value = *MaxRef(&zero, value);
}

/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar.particle) { \
                g_part_updatingPar.particle = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

void SimpleFlame_Update__FP8Particle(Particle *p)
{
    FlameMotion *m = &p->motion;
    float sinA, cosA, stepSin, stepCos;

    m->life -= 1.0f / 25.0f;
    if (m->life <= 0.0f) {
        DESTROY_PARTICLE(p);
        return;
    }
    Vec3Add(&m->pos, &m->velocity);
    Shrink(&p->size, m->shrink);
    cosA = p->cosA;
    sinA = p->sinA;
    stepSin = m->stepSin;
    stepCos = m->stepCos;
    p->cosA = stepCos * cosA - stepSin * sinA;
    p->sinA = stepCos * sinA + stepSin * cosA;
    p->color = (p->color & 0xFFFFFF) | (((int)((float)(p->motion.endAlpha - p->motion.startAlpha) * m->fade) + p->motion.startAlpha) << 24);
    if (m->parent != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, m->parent, &m->pos);
    } else {
        p->pos.x = m->pos.x;
        p->pos.y = m->pos.y;
        p->pos.z = m->pos.z;
    }
    m->fade += m->fadeStep;
}
