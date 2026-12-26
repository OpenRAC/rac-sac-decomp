/* DeflectParticles__21AglSimplePtlContainer -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounces the particles of a container off its deflection planes: every particle whose present position lies
 * behind a plane is thrown back from it.
 *
 * The retail frame has room for a second vector, behind the position, that no instruction uses. It is declared
 * here as a variable that nothing sets or reads; without it the values behind it have other places in the
 * frame.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct APlane {
    float x, y, z;                  /* 0x00 */
    float d;                        /* 0x0C */
} APlane;

typedef struct AglSimplePtl {
    char pad_00[0xC];
    float birth;                    /* 0x0C */
    char pad_10[0x10];
} AglSimplePtl;

/* A ring of particles, from the oldest at the tail up to the head. */
typedef struct PtlRing {
    int unk_00;                     /* 0x00 */
    AglSimplePtl *begin;            /* 0x04 */
    AglSimplePtl *end;              /* 0x08 */
    AglSimplePtl *head;             /* 0x0C */
    AglSimplePtl *tail;             /* 0x10 */
    int unk_14;                     /* 0x14 */
    unsigned int count;             /* 0x18 */
} PtlRing;

typedef struct AglDeflector {
    char pad_00[0xC];
    unsigned int planeCount;        /* 0x0C */
    float bounce;                   /* 0x10 */
    char pad_14[0xC];
    APlane planes[1];               /* 0x20 */
} AglDeflector;

typedef struct AglEmitProperties {
    char pad_00[0x6C];
    AglDeflector *deflector;        /* 0x6C */
} AglEmitProperties;

typedef struct AglPtlState {
    AglEmitProperties *properties;  /* 0x00 */
    float time;                     /* 0x04 */
    char pad_08[0xC];
    int particleCount;              /* 0x14 */
} AglPtlState;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    AglPtlState state;              /* 0x10 */
    char pad_28[0x38];
    PtlRing *ring;                  /* 0x60 */
} AglSimplePtlContainer;

extern void CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f(AglSimplePtlContainer *self,
    AglSimplePtl *particle, AVec3 *pos, float age);

extern void BounceOffPlane__21AglSimplePtlContainerP12AglSimplePtlRC5AVec3RC6APlanef(AglSimplePtlContainer *self,
    AglSimplePtl *particle, const AVec3 *pos, const APlane *plane, float bounce);

static __inline__ float PlaneDistance(const APlane *plane, const AVec3 *pos)
{
    return EeDot3(plane->x, plane->y, plane->z, pos->x, pos->y, pos->z) + plane->d;
}

static __inline__ AglSimplePtl *First(const PtlRing *ring)
{
    return ring->count ? ring->tail : 0;
}

static __inline__ AglSimplePtl *Next(const PtlRing *ring, AglSimplePtl *particle)
{
    AglSimplePtl *next = particle + 1;

    next = next == ring->end ? ring->begin : next;
    return next != ring->head ? next : 0;
}

static __inline__ float GetAge(const AglPtlState *state, float birth)
{
    return state->time - birth;
}

void DeflectParticles__21AglSimplePtlContainer(AglSimplePtlContainer *self)
{
    AglDeflector *deflector = self->state.properties->deflector;
    AglPtlState *state = &self->state;
    AglSimplePtl *particle;

    if (deflector->planeCount == 0 || state->particleCount == 0)
        return;
    particle = First(self->ring);
    do {
        const APlane *plane = deflector->planes;
        float age = GetAge(&self->state, particle->birth);
        unsigned int n = deflector->planeCount;

        while (n--) {
            AVec3 pos;
            AVec3 unused;

            CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f(self, particle, &pos, age);
            if (PlaneDistance(plane, &pos) < 0.0f)
                BounceOffPlane__21AglSimplePtlContainerP12AglSimplePtlRC5AVec3RC6APlanef(self, particle, &pos, plane,
                    deflector->bounce);
            plane++;
        }
        particle = Next(self->ring, particle);
    } while (particle != 0);
}
