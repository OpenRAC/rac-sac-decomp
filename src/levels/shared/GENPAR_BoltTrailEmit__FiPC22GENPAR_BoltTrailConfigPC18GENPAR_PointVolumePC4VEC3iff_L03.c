/* GENPAR_BoltTrailEmit__FiPC22GENPAR_BoltTrailConfigPC18GENPAR_PointVolumePC4VEC3iff -- 1496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the trail particles of a bolt along the last displacement: each one
 * starts a little farther back in time. The second routine updates and draws the
 * particles of the system declared next in the module.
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

extern int rand(void);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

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


/* Projects a rotated card on the screen; jumps to the label when the card is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosA * halfW) - fabsf(sinA * halfW); \
        sinH = sinA * halfH; \
        cosH = cosA * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)


static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

typedef struct GENPAR_BoltTrailConfig {
    char pad_00[0x14];
    float gravity;                          /* 0x14 */
    float decay;                            /* 0x18 */
} GENPAR_BoltTrailConfig;

typedef struct BoltTrailParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_BoltTrailConfig *config;   /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
} BoltTrailParticle;

void GENPAR_BoltTrailEmit__FiPC22GENPAR_BoltTrailConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const GENPAR_BoltTrailConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float x = volume->center.x;
    float y = volume->center.y;
    float z = volume->center.z;
    int count;

    rand();
    while (wanted > 0) {
        BoltTrailParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        BoltTrailParticle *end;
        BoltTrailParticle *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float age = 1.0f - time;
            VEC3 *v = &p->velocity;
            float vx, vy, vz, px, py, pz;

            vz = velocity->z;
            vx = velocity->x;
            vy = velocity->y;
            px = x + vx * age;py = y + vy * age;pz = z + vz * age;
            vy += config->gravity * age;
            v->z = vz;v->x = vx;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            v->y = vy;
            p->life = 1.0f - age * config->decay;p->config = config;
            time += timeStep;
        }
        wanted -= count;
    }
}

/* The particle systems that follow the emitter in the original file, one per level. */
typedef struct CloudConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    char pad_10[0xC];
    float decay;                            /* 0x1C */
    float growth;                           /* 0x20 */
    float fadeRate;                         /* 0x24 */
    unsigned int color;                     /* 0x28 */
    float alpha;                            /* 0x2C */
} CloudConfig;

typedef struct CloudParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const CloudConfig *config;              /* 0x10 */
    float cosA, sinA;                       /* 0x14 */
    float cosStep, sinStep;                 /* 0x1C */
} CloudParticle;

static int func_L03_173028(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    unsigned int width, height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        CloudParticle *p = (CloudParticle *)node->data + node->first;
        CloudParticle *end = p + node->count;

        do {
            const CloudConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half, fade;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size + config->growth * life;
            fade = MinFloat(1.0f, config->fadeRate * life);
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = config->color | ((int)(config->alpha * fade) << 24);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((CloudParticle *)node->data + node->first);
    }
    return 0;
}
