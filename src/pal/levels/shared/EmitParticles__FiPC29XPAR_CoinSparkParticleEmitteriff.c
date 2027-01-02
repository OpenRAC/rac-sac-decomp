/* EmitParticles__FiPC29XPAR_CoinSparkParticleEmitteriff -- 2484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits coin sparks around a point, flying away from it in random directions.
 * The second function ages the coins of a group, bounces them off the floor and
 * writes a coin card and a flash card for each one that is on the screen.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_CoinSparkParticleEmitter {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float size0, size1;                     /* 0x10 */
    float life0, life1;                     /* 0x18 */
    float speed0, speed1;                   /* 0x20, per second */
    float field_28;                         /* 0x28 */
    unsigned int color;                     /* 0x2C */
} XPAR_CoinSparkParticleEmitter;

typedef struct CoinSpark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float field_28;                         /* 0x28 */
} CoinSpark;

typedef struct CoinParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    unsigned char orientation;              /* 0x24, two bits for the coin, the rest for the flash */
    char pad_25[3];
    float coinSize0, coinSize1;             /* 0x28, at birth and at the end */
    float flashSize0, flashSize1;           /* 0x30 */
    float floorY;                           /* 0x38 */
} CoinParticle;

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

/* The texture coordinates of two opposite corners. */
typedef struct CornerPair {
    unsigned int first;                     /* 0x00 */
    unsigned int second;                    /* 0x04 */
} CornerPair;

/* One pair for each orientation of a card. */
typedef struct CornerTable {
    CornerPair pair[4];                     /* 0x00 */
} CornerTable;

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

static __inline__ float Lerp(float end, float start, float t)
{
    return (start - end) * t + end;
}

/* The smaller of two values, without a branch. */
static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void SetPosition(SpriteVertex *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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
static __inline__ void InitSpark(CoinSpark *p, const XPAR_CoinSparkParticleEmitter *e)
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

void EmitParticles__FiPC29XPAR_CoinSparkParticleEmitteriff(int system, const XPAR_CoinSparkParticleEmitter *e,
    int wanted, float age, float step)
{
    while (wanted > 0) {
        int count;
        CoinSpark *sparks = (CoinSpark *)PAR_Emit__FPiii(&count, system, wanted);
        CoinSpark *p;
        CoinSpark *end;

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

/* A card is a sprite: two vertices at opposite corners. */
#define PUT_CARD(v, st0, st1, color, x0, y0, x1, y1, z) \
    do { \
        (v)[0].st = st0; \
        SetPosition(&(v)[0], x0, y0, z); \
        (v)[0].rgba = color; \
        PUT_VERTEX(&(v)[1], st1, color, x1, y1, z); \
        (v) += 2; \
    } while (0)

/* The corners of the four orientations of a card. */
#define CORNER_TABLE(first0, second0, first1, second1, first2, second2, first3, second3) \
    ({ \
        CornerPair pairs[4] = { \
            { first0, second0 }, \
            { first1, second1 }, \
            { first2, second2 }, \
            { first3, second3 } \
        }; \
        *(CornerTable *)pairs; \
    })

int func_L03_16E0D8(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = (SpriteVertex *)vertices;
    SpriteVertex *end = v + maxVertices;
    unsigned int right = context->width;
    unsigned int bottom = context->height << 16;
    unsigned int middle = bottom >> 1;
    CornerTable coinCorners = CORNER_TABLE(
        0, right | middle,
        middle, right,
        right, middle,
        right | middle, 0);
    CornerTable flashCorners = CORNER_TABLE(
        middle, right | bottom,
        bottom, right | middle,
        right | middle, bottom,
        right | bottom, middle);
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
        CoinParticle *p;
        CoinParticle *last;

        if (room < block->count * 4) {
            block->count = room / 4;
            if (block->count == 0) {
                continue;
            }
        }
        p = (CoinParticle *)block->data + block->first;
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
                float coinSize, flashSize;
                float sx, sy, sz, w, inv, dx, dy, dz, screenX, screenY, screenZ, coin, flash;
                float coinX, coinY, flashX, flashY;
                float coinEdgeX, coinEdgeY, flashEdgeX, flashEdgeY;
                int coinLeft, coinTop, coinRight, coinBottom;
                int flashLeft, flashTop, flashRight, flashBottom, depth;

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
                coinSize = Lerp(p->coinSize1, p->coinSize0, t);
                flashSize = Lerp(p->flashSize1, p->flashSize0, t);
                /* Skip the coin when it is behind the camera or its cards are off the screen. */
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
                    coin = coinSize * inv;
                    flash = flashSize * inv;
                    coinX = scaleX * coin;
                    coinY = scaleY * coin;
                    flashX = scaleX * flash;
                    flashY = scaleY * flash;
                    screenX = centerX + dx;
                    screenY = centerY + dy;
                    screenZ = centerZ + dz;
                    coinEdgeX = fabsf(dx) - coinX;
                    coinEdgeY = fabsf(dy) - coinY;
                    flashEdgeX = fabsf(dx) - flashX;
                    flashEdgeY = fabsf(dy) - flashY;
                    coinLeft = screenX - coinX;
                    coinTop = screenY - coinY;
                    coinRight = screenX + coinX;
                    coinBottom = screenY + coinY;
                    flashLeft = screenX - flashX;
                    flashTop = screenY - flashY;
                    flashRight = screenX + flashX;
                    flashBottom = screenY + flashY;
                    depth = screenZ;
                    if (limitX < coinEdgeX || limitY < coinEdgeY) goto next;
                    if (limitX < flashEdgeX || limitY < flashEdgeY) goto next;
                } while (0);
                {
                    float fade = t * 255.9f * t;
                    int coinTurn = p->orientation & 3;
                    int flashTurn = p->orientation >> 2;
                    unsigned int coinColor = p->color | ((int)fade << 24);
                    unsigned int flashColor = ((int)((255.9f - fade) * MinFloat(t * 5.0f, 1.0f)) << 24) | 0xFFFFFF;
                    unsigned int coinFirst = coinCorners.pair[coinTurn].first;
                    unsigned int coinSecond = coinCorners.pair[coinTurn].second;
                    unsigned int flashFirst = flashCorners.pair[flashTurn].first;
                    unsigned int flashSecond = flashCorners.pair[flashTurn].second;

                    PUT_CARD(v, coinFirst, coinSecond, coinColor, coinLeft, coinTop, coinRight, coinBottom, depth);
                    PUT_CARD(v, flashFirst, flashSecond, flashColor, flashLeft, flashTop, flashRight, flashBottom, depth);
                }
            }
        next:
            p++;
        } while (p != last);
        block->count = last - ((CoinParticle *)block->data + block->first);
    }
    return v - (SpriteVertex *)vertices;
}
