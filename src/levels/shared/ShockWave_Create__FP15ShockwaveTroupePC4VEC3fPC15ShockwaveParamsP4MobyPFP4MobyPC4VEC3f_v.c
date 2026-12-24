/* ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a shockwave at a position and gives each of its particles a random
 * phase, a random speed and a random colour from the parameters.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;
struct ShockwaveTroupe;

typedef void (*ShockwaveHitFn)(struct Moby *moby, const VEC3 *pos, float radius);

typedef union ShockwaveColor {
    unsigned int value;
    struct {
        unsigned char r, g, b, a;
    } part;
} ShockwaveColor;

typedef struct ShockwaveParams {
    char pad_00[8];
    float duration; /* 0x08 */
    char pad_0C[0xC];
    int minSpeed;         /* 0x18 */
    int maxSpeed;         /* 0x1C */
    ShockwaveColor color; /* 0x20 */
    float minBlend;       /* 0x24 */
} ShockwaveParams;

typedef struct ShockwaveParticle {
    float phase;        /* 0x00 */
    float speed;        /* 0x04 */
    float field_08;     /* 0x08 */
    float field_0C;     /* 0x0C */
    unsigned int color; /* 0x10 */
} ShockwaveParticle;

typedef struct Shockwave {
    ShockwaveParticle particles[32]; /* 0x000 */
    VEC3 pos;                        /* 0x280 */
    const ShockwaveParams *params;   /* 0x28C */
    float rate;                      /* 0x290 */
    float life;                      /* 0x294 */
    float radius;                    /* 0x298 */
    struct Moby *moby;               /* 0x29C */
    ShockwaveHitFn onHit;            /* 0x2A0 */
} Shockwave;

extern int rand(void);
extern Shockwave *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, struct ShockwaveTroupe *troupe, int n);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ int RandInt(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandIntRange(int min, int max)
{
    return min + RandInt(max - min);
}

static __inline__ float RandRange(float min, float max)
{
    return min + (max - min) * RandFloat();
}

void ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(struct ShockwaveTroupe *troupe, const VEC3 *pos, float radius, const ShockwaveParams *params, struct Moby *moby, ShockwaveHitFn onHit)
{
    int count;
    Shockwave *wave = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

    if (count != 0) {
        unsigned int color;
        int i;

        Copy(&wave->pos, pos);
        wave->life = 1.0f;
        wave->radius = radius;
        wave->moby = moby;
        wave->onHit = onHit;
        wave->params = params;
        wave->rate = 1.0f / params->duration;
        color = params->color.part.a << 24;
        for (i = 0; i < 32; i++) {
            ShockwaveParticle *particle = &wave->particles[i];

            particle->field_08 = 0.0f;
            particle->field_0C = 0.0f;
            particle->phase = RandFloat();
            particle->speed = RandIntRange(params->minSpeed, params->maxSpeed);
            particle->color = COLOR_Lerp__FUiUif(color, params->color.value, RandRange(params->minBlend, 1.0f));
        }
    }
}
