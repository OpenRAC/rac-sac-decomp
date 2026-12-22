/* GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff -- 1528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles that stay at a point and turns at a random speed one way or the other.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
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

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]


static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_UVColorRotConfig {
    char pad_00[0xC];
    float minPitch;                         /* 0x0C */
    char pad_10[0x4];
    float decay;                            /* 0x14 */
    char pad_18[0x10];
    float pitchScale;                       /* 0x28 */
} GENPAR_UVColorRotConfig;

typedef struct UVColorRotParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorRotConfig *config;  /* 0x10 */
    float cosYaw;                           /* 0x14 */
    float sinYaw;                           /* 0x18 */
    float cosPitch;                         /* 0x1C */
    float sinPitch;                         /* 0x20 */
} UVColorRotParticle;

void GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_UVColorRotConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep)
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
        UVColorRotParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        UVColorRotParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ;

            age = 1.0f - start;
            posX = centerX;
            posY = centerY;
            posZ = centerZ;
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
            SetVec3(&p->pos, posX, posY, posZ);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* The particle system that follows the emitter in the original file. */
/* A drip that leaves its starting point along a straight line and fades in size. */
typedef struct DripParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
} DripParticle;

static int func_L23_0F8290(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        DripParticle *p = (DripParticle *)node->data + node->first;
        DripParticle *end = p + node->count;

        do {
            float life = p->life;
            float px, py, pz, half;
            float x, y, w, inv, screenX, screenY, sx, sy, extentX, extentY;
            VEC3 pos;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x + p->velocity.x * life;
            py = p->pos.y + p->velocity.y * life;
            pz = p->pos.z + p->velocity.z * life;
            half = p->size * (2.5f * life + -1.5625f * life * life);
            p->life = life - p->decay;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                sx = scaleX * (half * inv);
                sy = scaleY * (half * inv);
                extentX = fabsf(screenX) - sx;
                extentY = fabsf(screenY) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            color = p->color;
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((DripParticle *)node->data + node->first);
    }
    return 0;
}
