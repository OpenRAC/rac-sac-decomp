/* GENPAR_QwarkBlasterSmokeRingEmit__FiPC34GENPAR_QwarkBlasterSmokeRingConfigPC18GENPAR_PointVolumeiff -- 1472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke particles of a blaster ring: every one starts at the centre of
 * the volume and leaves in a random direction close to the plane of the ring. The
 * second routine updates and draws the particles of the system declared next in
 * the module.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern float cosf(float x);
extern float floorf(float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static __inline__ unsigned int WithAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

typedef struct GENPAR_QwarkBlasterSmokeRingConfig {
    float life;                             /* 0x00 */
    float size1, size0;                     /* 0x04 */
    unsigned int color;                     /* 0x0C */
    float minPitch, maxPitch;               /* 0x10 */
    float decay;                            /* 0x18 */
    float sizeScale;                        /* 0x1C */
    unsigned int rgb;                       /* 0x20 */
    float alpha;                            /* 0x24 */
    float pitchScale;                       /* 0x28 */
} GENPAR_QwarkBlasterSmokeRingConfig;

typedef struct SmokeRingParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_QwarkBlasterSmokeRingConfig *config; /* 0x10 */
    float cosYaw, sinYaw;                   /* 0x14 */
    float cosPitch, sinPitch;               /* 0x1C */
} SmokeRingParticle;

void GENPAR_QwarkBlasterSmokeRingEmit__FiPC34GENPAR_QwarkBlasterSmokeRingConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_QwarkBlasterSmokeRingConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep)
{
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        SmokeRingParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        SmokeRingParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;

            age = 1.0f - start;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw;
            p->sinYaw = sinYaw;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, centerX, centerY, centerZ);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            start += timeStep;
        }
        wanted -= count;
    }
}

typedef struct SmokeConfig {
    char pad_00[0x18];
    float baseSize;                         /* 0x18 */
    char pad_1C[0x18];
    float sizeScale;                        /* 0x34 */
    float fadeScale;                        /* 0x38 */
    char pad_3C[4];
    float alpha;                            /* 0x40 */
} SmokeConfig;

typedef struct SmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const SmokeConfig *config;              /* 0x10 */
    float decay;                            /* 0x14 */
    float cosA, sinA;                       /* 0x18 */
    float cosStep, sinStep;                 /* 0x20 */
    unsigned int color;                     /* 0x28 */
} SmokeParticle;

static int func_L11_15EBF0(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    unsigned int size;
    PAR_Group *node;

    size = context->width | (context->height << 16);
    for (node = group->next; node != group; node = node->next) {
        SmokeParticle *p = (SmokeParticle *)node->data + node->first;
        SmokeParticle *end = p + node->count;

        do {
            const SmokeConfig *config = p->config;
            float life = p->life - p->decay;
            float cosA, sinA, half, fade, c, s, cs, ss;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            half = config->baseSize + config->sizeScale * life;
            fade = MinFloat(1.0f, config->fadeScale * life);
            p->cosA = cosA;
            p->sinA = sinA;
            color = WithAlpha(p->color, (int)(config->alpha * fade));
            SetVec3(&pos, p->pos.x, p->pos.y, p->pos.z);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), half, half, color, cosA, sinA, 0,
                0.0f / (float)context->width, (float)(size & 0xFFFF) / (float)context->width,
                0.0f / (float)context->height, (float)((size >> 16) & 0xFFFF) / (float)context->height);
            p++;
        } while (p != end);
        node->count = end - ((SmokeParticle *)node->data + node->first);
    }
    return 0;
}
