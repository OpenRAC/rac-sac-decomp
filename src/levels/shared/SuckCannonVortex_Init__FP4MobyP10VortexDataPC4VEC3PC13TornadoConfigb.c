/* SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the vortex of the suck cannon: lays its seven rings along the aim of
 * the player, or straight up for a tornado with its own configuration, sets
 * their widths, pulses and fading colours, and scatters the dust.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 left;                              /* 0x00 */
    float pad_0C;
    VEC3 up;                                /* 0x10 */
    float pad_1C;
    VEC3 forward;                           /* 0x20 */
} AimMatrix;

typedef struct Moby Moby;

#define VORTEX_RINGS 7
#define VORTEX_DUST 20

typedef struct TornadoConfig {
    float scale;                            /* 0x00 */
    float radius[VORTEX_RINGS];             /* 0x04 */
    float dustSize;                         /* 0x20 */
    float speed;                            /* 0x24 */
} TornadoConfig;

typedef struct VortexRing {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float radius;                           /* 0x18 */
    float pulse;                            /* 0x1C */
    unsigned int color;                     /* 0x20 */
} VortexRing;                               /* 0x24 */

typedef struct VortexDust {
    unsigned int ring;                      /* 0x00 */
    float angle;                            /* 0x04 */
    float t;                                /* 0x08 */
    unsigned int material;                  /* 0x0C */
    float size;                             /* 0x10 */
    unsigned int color;                     /* 0x14 */
} VortexDust;                               /* 0x18 */

typedef struct VortexData {
    Moby *moby;                             /* 0x00 */
    float spin;                             /* 0x04 */
    float scroll;                           /* 0x08 */
    const TornadoConfig *config;            /* 0x0C */
    int frames;                             /* 0x10 */
    unsigned char deferDraw;                /* 0x14 */
    char pad_15[3];
    VortexRing rings[VORTEX_RINGS];         /* 0x18 */
    VortexDust dust[VORTEX_DUST];           /* 0x114 */
} VortexData;

extern const VEC3 G_UpVector;
extern VEC3 g_zeroVec3;
extern float D_L03_002D8EB8[];              /* the radius of every ring */
extern float D_L03_002D8ED8[];              /* the distance from ring to ring */

extern AimMatrix *PLAYER_GetAimMatrix__Fv(void);
extern void func_L03_152328(VortexDust *dust, const TornadoConfig *config, int anywhere, int atStart);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Brings a value that left the range by less than its length back into it. */
static __inline__ void Wrap(float *value, const float *low, const float *high)
{
    if (*value < *low) {
        *value = *high - (*low - *value);
    } else if (*value > *high) {
        *value = *value - *high + *low;
    }
}

void SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(Moby *moby, VortexData *self, const VEC3 *start, const TornadoConfig *config, int deferDraw)
{
    VEC3 pos;
    VEC3 dir;
    unsigned int i;
    int j;

    Copy(&pos, start);
    if (config) {
        Copy(&dir, &G_UpVector);
    } else {
        Copy(&dir, &PLAYER_GetAimMatrix__Fv()->forward);
    }
    for (i = 0; i < VORTEX_RINGS; i++) {
        AddScaled(&pos, &pos, &dir, D_L03_002D8ED8[i]);
        Copy(&self->rings[i].pos, &pos);
        Copy(&self->rings[i].velocity, &g_zeroVec3);
        self->rings[i].radius = config ? config->radius[i] * config->scale : D_L03_002D8EB8[i];
        self->rings[i].pulse = D_L03_002D8ED8[i];
        {
            float low = 0.0f;
            float high = 0.1f;

            Wrap(&self->rings[i].pulse, &low, &high);
        }
        if (i >= 3) {
            unsigned int alpha = (float)(VORTEX_RINGS - i) * 0.25f * 255.0f;

            self->rings[i].color = (alpha << 24) | 0xFFFFFF;
        } else {
            self->rings[i].color = 0xFFFFFFFF;
        }
    }
    self->moby = moby;
    self->config = config;
    self->deferDraw = deferDraw;
    self->spin = 0.0f;
    self->scroll = 0.0f;
    self->frames = 0;
    for (j = 0; j < VORTEX_DUST; j++) {
        func_L03_152328(&self->dust[j], self->config, 1, 0);
    }
}
