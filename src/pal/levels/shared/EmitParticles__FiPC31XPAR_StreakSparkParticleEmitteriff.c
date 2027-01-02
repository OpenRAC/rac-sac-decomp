/* EmitParticles__FiPC31XPAR_StreakSparkParticleEmitteriff -- 1820 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits streak sparks around a point, flying away from it in random directions.
 * The second function ages the streaks of a group, bounces them off the floor and
 * writes a card for each one, turned to the camera and laid along its flight. It
 * also keeps a copy of the flight direction that nothing reads.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_StreakSparkParticleEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float size0, size1;                     /* 0x10 */
    float life0, life1;                     /* 0x18 */
    float speed0, speed1;                   /* 0x20, per second */
    float field_28;                         /* 0x28 */
    float field_2C;                         /* 0x2C */
    unsigned int color;                     /* 0x30 */
} XPAR_StreakSparkParticleEmitter;

typedef struct StreakSpark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float field_28;                         /* 0x28 */
    float field_2C;                         /* 0x2C */
} StreakSpark;

typedef struct StreakParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float floorY;                           /* 0x28 */
} StreakParticle;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct DRAW_RenderContext {
    char pad_00[0x40];
    VEC3 field_40;                          /* 0x40 */
    float pad_4C;
    VEC3 field_50;                          /* 0x50 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

typedef struct StreakVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} StreakVertex;

extern const VEC3 G_UpVector;
extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *dst, float seed0, float seed1);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *axis0,
    const VEC3 *axis1);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* Unit vector along `in`, or the fallback when `in` is too short. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;

    if (square < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        float inverse = 1.0f / sqrtf(square);

        Scale(out, in, inverse);
    }
}

/* The axes of a card that faces the camera. */
typedef struct CardBasis {
    VEC3 up;                                /* 0x00 */
    VEC3 left;                              /* 0x0C */
    VEC3 forward;                           /* 0x18 */
} CardBasis;

static __inline__ void LookAt(CardBasis *basis, const VEC3 *forward, const DRAW_RenderContext *render)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&basis->up, &basis->left, forward, &render->field_50, &render->field_40);
    Copy(&basis->forward, forward);
}

/* Starts one spark somewhere in the sphere of the emitter. */
static __inline__ void InitSpark(StreakSpark *p, const XPAR_StreakSparkParticleEmitter *e)
{
    VEC3 dir;
    float speed = RandomRange(e->speed0, e->speed1);
    float life = RandomRange(e->life0, e->life1);
    float size = RandomRange(e->size0, e->size1);
    float distance = RandomUnit() * e->radius;
    float seed0 = rand();
    float seed1 = rand();

    MU_RandSeedDirectionVec3__FP4VEC3ff(&dir, seed0, seed1);
    speed *= 1.0f / 25.0f;
    p->time = 0.0f;
    p->rate = 1.0f / life;
    p->pos.x = e->center.x + dir.x * distance;
    p->pos.y = e->center.y + dir.y * distance;
    p->pos.z = e->center.z + dir.z * distance;
    Scale(&p->vel, &dir, speed);
    p->color = e->color;
    p->size = size;
    p->field_28 = e->field_2C;
    p->field_2C = e->field_28 * (1.0f / (1.0f / 25.0f));
}

void EmitParticles__FiPC31XPAR_StreakSparkParticleEmitteriff(int system, const XPAR_StreakSparkParticleEmitter *e,
    int wanted, float age, float step)
{
    while (wanted > 0) {
        int count;
        StreakSpark *sparks = (StreakSpark *)PAR_Emit__FPiii(&count, system, wanted);
        StreakSpark *p;
        StreakSpark *end;

        if (count == 0) {
            break;
        }
        end = sparks + count;
        for (p = sparks; p != end; p++) {
            InitSpark(p, e);
        }
        wanted -= count;
    }
}

static __inline__ void PutVertex(StreakVertex *v, unsigned int st, unsigned int rgba, float x, float y, float z)
{
    v->st = st;
    v->rgba = rgba;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

#define PUT_VERTEX(v, st, color, x, y, z) \
    do { \
        PutVertex(v, st, color, x, y, z); \
    } while (0)

/* A card is a strip of four corners, the first and the last one doubled. */
#define PUT_CARD(v, color, x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3) \
    do { \
        PUT_VERTEX(&(v)[0], 0, color, x0, y0, z0); \
        PUT_VERTEX(&(v)[1], 0, color, x0, y0, z0); \
        PUT_VERTEX(&(v)[2], bottom, color, x1, y1, z1); \
        PUT_VERTEX(&(v)[3], right, color, x2, y2, z2); \
        PUT_VERTEX(&(v)[4], right | bottom, color, x3, y3, z3); \
        PUT_VERTEX(&(v)[5], right | bottom, color, x3, y3, z3); \
        (v) += 6; \
    } while (0)

int func_L03_16D968(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    StreakVertex *v = (StreakVertex *)vertices;
    StreakVertex *end = v + maxVertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        int room = end - v;
        StreakParticle *p;
        StreakParticle *last;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (StreakParticle *)block->data + block->first;
        last = p + block->count;
        do {
            float time = p->time + 1.0f / 25.0f;
            float t = 1.0f - time * p->rate;

            if (t < 0.0f) {
                *p = *--last;
            } else {
                float speedX = p->vel.x;
                float speedY = p->vel.y - 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
                float speedZ = p->vel.z;
                float x = p->pos.x + speedX;
                float y = p->pos.y + speedY;
                float z = p->pos.z + speedZ;
                float size;
                unsigned int color;
                VEC3 dir;
                CardBasis basis;

                p->time = time;
                if (y < p->floorY) {
                    speedX *= 0.9f;
                    speedY *= -0.75f;
                    speedZ *= 0.9f;
                    y = p->floorY * 2.0f - y;
                    p->vel.x = speedX;
                    p->vel.z = speedZ;
                }
                p->vel.y = speedY;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                size = p->size;
                NormalizeOr(&dir, &p->vel, &G_UpVector);
                LookAt(&basis, &dir, context->render);
                {
                    float upX = basis.up.x * size;
                    float upY = basis.up.y * size;
                    float upZ = basis.up.z * size;
                    float leftX = basis.left.x * size;
                    float leftY = basis.left.y * size;
                    float leftZ = basis.left.z * size;
                    float bottomX = x - upX;
                    float bottomY = y - upY;
                    float bottomZ = z - upZ;
                    float topX = x + upX;
                    float topY = y + upY;
                    float topZ = z + upZ;
                    float bottomRightX = bottomX - leftX;
                    float bottomRightY = bottomY - leftY;
                    float bottomRightZ = bottomZ - leftZ;
                    float bottomLeftX = bottomX + leftX;
                    float bottomLeftY = bottomY + leftY;
                    float bottomLeftZ = bottomZ + leftZ;
                    float topRightX = topX - leftX;
                    float topRightY = topY - leftY;
                    float topRightZ = topZ - leftZ;
                    float topLeftX = topX + leftX;
                    float topLeftY = topY + leftY;
                    float topLeftZ = topZ + leftZ;
                    unsigned int right = 0x8000;
                    unsigned int bottom = 0x80000000;

                    color = p->color | ((int)(t * 255.9f) << 24);
                    PUT_CARD(v, color, bottomRightX, bottomRightY, bottomRightZ, bottomLeftX, bottomLeftY, bottomLeftZ,
                        topRightX, topRightY, topRightZ, topLeftX, topLeftY, topLeftZ);
                }
                p++;
            }
        } while (p != last);
        block->count = last - ((StreakParticle *)block->data + block->first);
    }
    return v - (StreakVertex *)vertices;
}
