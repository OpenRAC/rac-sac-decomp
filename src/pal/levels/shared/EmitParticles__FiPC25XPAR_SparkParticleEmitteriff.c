/* EmitParticles__FiPC25XPAR_SparkParticleEmitteriff -- 2044 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits sparks around a point, flying away from it in random directions.
 * The second function ages the sparks of a group, bounces them off the floor, turns
 * them and writes a rotated card for each one that is on the screen. The first and
 * the last corner of a card are written twice, to separate it from its neighbours.
 * Adapted from rac-sac-decomp src/levels/shared/EmitParticles__FiPC29XPAR_CoinSparkParticleEmitteriff.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_SparkParticleEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float size0, size1;                     /* 0x10 */
    float life0, life1;                     /* 0x18 */
    float speed0, speed1;                   /* 0x20, per second */
    float field_28;                         /* 0x28 */
    unsigned int color;                     /* 0x2C */
} XPAR_SparkParticleEmitter;

typedef struct Spark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float field_28;                         /* 0x28 */
} Spark;

typedef struct SpinSpark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float floorY;                           /* 0x28 */
    float cosine, sine;                     /* 0x2C, of the turn of the card */
    float stepCosine, stepSine;             /* 0x34, of the turn in one frame */
} SpinSpark;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

/* The view of the frame: the projection matrix, then the screen. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 center;                            /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short width;                   /* 0x04, of the texture */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

typedef struct SpriteVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    short x, y, z;                          /* 0x08 */
} __attribute__((aligned(4))) SpriteVertex;

extern int rand(void);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *dst, float seed0, float seed1);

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

static __inline__ void PutVertex(SpriteVertex *v, unsigned int st, unsigned int rgba, int x, int y, int z)
{
    v->st = st;
    v->rgba = rgba;
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Starts one spark somewhere in the sphere of the emitter. */
static __inline__ void InitSpark(Spark *p, const XPAR_SparkParticleEmitter *e)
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
    p->field_28 = e->field_28;
}

void EmitParticles__FiPC25XPAR_SparkParticleEmitteriff(int system, const XPAR_SparkParticleEmitter *e,
    int wanted, float age, float step)
{
    while (wanted > 0) {
        int count;
        Spark *sparks = (Spark *)PAR_Emit__FPiii(&count, system, wanted);
        Spark *p;
        Spark *end;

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

#define PUT_VERTEX(v, st, color, x, y, z) \
    do { \
        PutVertex(v, st, color, x, y, z); \
    } while (0)

int func_L03_16C600(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = (SpriteVertex *)vertices;
    SpriteVertex *end = v + maxVertices;
    unsigned int right = context->width;
    unsigned int bottom = context->height << 16;
    unsigned int corner = right | bottom;
    const DRAW_RenderContext *render = context->render;
    float centerX = render->center.x;
    float centerY = render->center.y;
    float centerZ = render->center.z;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m02 = render->m[0][2];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m12 = render->m[1][2];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m22 = render->m[2][2];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m32 = render->m[3][2];
    float m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        int room = end - v;
        SpinSpark *p;
        SpinSpark *last;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (SpinSpark *)block->data + block->first;
        last = p + block->count;
        do {
            float time = p->time + 1.0f / 25.0f;
            float t = 1.0f - time * p->rate;

            if (t < 0.0f) {
                *p = *--last;
                continue;
            } else {
                float speedX = p->vel.x;
                float speedY = p->vel.y - 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
                float speedZ = p->vel.z;
                float x = p->pos.x + speedX;
                float y = p->pos.y + speedY;
                float z = p->pos.z + speedZ;
                float stepSine = p->stepSine;
                float stepCosine = p->stepCosine;
                float oldCosine = p->cosine;
                float oldSine = p->sine;
                float cosine = stepCosine * oldCosine - stepSine * oldSine;
                float sine = stepCosine * oldSine + stepSine * oldCosine;
                float size;
                float sx, sy, sz, w, inv, dx, dy, dz, scaled, halfX, halfY, screenX, screenY, screenZ;
                float cosX, sinX, sinY, cosY, edgeX, edgeY;
                int x0, y0, x1, y1, x2, y2, x3, y3, depth;

                p->time = time;
                if (y < p->floorY) {
                    speedX *= 0.9f;
                    speedZ *= 0.9f;
                    speedY *= -0.75f;
                    y = p->floorY * 2.0f - y;
                    p->vel.x = speedX;
                    p->vel.z = speedZ;
                }
                p->vel.y = speedY;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                p->cosine = cosine;
                p->sine = sine;
                size = p->size;
                /* Skip the spark when it is behind the camera or its card is off the screen. */
                do {
                    sx = x * m00 + y * m10 + z * m20 + m30;
                    sy = x * m01 + y * m11 + z * m21 + m31;
                    sz = x * m02 + y * m12 + z * m22 + m32;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    dx = sx * inv;
                    dy = sy * inv;
                    dz = sz * inv;
                    scaled = size * inv;
                    halfX = scaleX * scaled;
                    halfY = scaleY * scaled;
                    cosX = cosine * halfX;
                    sinX = sine * halfX;
                    sinY = sine * halfY;
                    cosY = cosine * halfY;
                    screenX = centerX + dx;
                    screenY = centerY + dy;
                    screenZ = centerZ + dz;
                    edgeX = fabsf(dx) - fabsf(cosX) - fabsf(sinX);
                    edgeY = fabsf(dy) - fabsf(sinY) - fabsf(cosY);
                    x0 = screenX - cosX - sinX;
                    y0 = screenY - sinY + cosY;
                    x1 = screenX - cosX + sinX;
                    y1 = screenY - sinY - cosY;
                    x2 = screenX + cosX - sinX;
                    y2 = screenY + sinY + cosY;
                    x3 = screenX + cosX + sinX;
                    y3 = screenY + sinY - cosY;
                    depth = screenZ;
                    if (limitX < edgeX || limitY < edgeY) goto next;
                } while (0);
                {
                    unsigned int color = p->color | ((int)(t * 255.9f) << 24);

                    PUT_VERTEX(&v[0], 0, color, x0, y0, depth);
                    PUT_VERTEX(&v[1], 0, color, x0, y0, depth);
                    PUT_VERTEX(&v[2], bottom, color, x1, y1, depth);
                    PUT_VERTEX(&v[3], right, color, x2, y2, depth);
                    PUT_VERTEX(&v[4], corner, color, x3, y3, depth);
                    PUT_VERTEX(&v[5], corner, color, x3, y3, depth);
                    v += 6;
                }
            }
        next:
            p++;
        } while (p != last);
        block->count = last - ((SpinSpark *)block->data + block->first);
    }
    return v - (SpriteVertex *)vertices;
}
