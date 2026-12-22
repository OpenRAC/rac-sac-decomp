/* GENPAR_BoltShineEmit__FiPC22GENPAR_BoltShineConfigPC18GENPAR_PointVolumeiff -- 1188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the shine of a bolt at one point: each particle starts a little farther back in time. The second routine updates and draws the particles of the system declared next in the module.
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
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Packs four float channels into an ABGR colour. */
static __inline__ unsigned int PackColor(float r, float g, float b, float a)
{
    unsigned int color = (int)a << 24;
    color |= (int)b << 16;
    color |= (int)g << 8;
    color |= (int)r;
    return color;
}

typedef struct GENPAR_BoltShineConfig {
    char pad_00[0xC];
    float decay;                            /* 0x0C */
} GENPAR_BoltShineConfig;

typedef struct BoltShineParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_BoltShineConfig *config;   /* 0x10 */
} BoltShineParticle;

void GENPAR_BoltShineEmit__FiPC22GENPAR_BoltShineConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_BoltShineConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep)
{
    float x = volume->center.x;
    float y = volume->center.y;
    float z = volume->center.z;
    int count;

    rand();
    while (wanted > 0) {
        BoltShineParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        BoltShineParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float age = 1.0f - time;

            SetVec3(&p->pos, x, y, z);
            p->life = 1.0f - age * config->decay;
            p->config = config;
            time += timeStep;
        }
        wanted -= count;
    }
}

typedef struct ShineConfig {
    char pad_00[0xC];
    float baseSize;                         /* 0x0C */
    char pad_10[0x4];
    float gravity;                          /* 0x14 */
    float decay;                            /* 0x18 */
    float sizeScale;                        /* 0x1C */
    float fadeScale;                        /* 0x20 */
    float red, green, blue, alpha;          /* 0x24 */
} ShineConfig;

typedef struct ShineParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const ShineConfig *config;               /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
} ShineParticle;

static int func_L01_1458C8(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    render = context->render;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    for (node = group->next; node != group; node = node->next) {
        ShineParticle *p = (ShineParticle *)node->data + node->first;
        ShineParticle *end = p + node->count;

        do {
            const ShineConfig *config = p->config;
            float life = p->life - config->decay;
            float size, fade;
            float posX, posY, posZ;
            float x, y, w, inv, px, py, sx, sy, extentX, extentY;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            p->velocity.y += config->gravity;
            posX = p->pos.x + p->velocity.x;
            posY = p->pos.y + p->velocity.y;
            posZ = p->pos.z + p->velocity.z;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            size = config->baseSize + config->sizeScale * life;
            fade = MinFloat(1.0f, config->fadeScale * life);
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                px = x * inv;
                py = y * inv;
                sx = scaleX * (size * inv);
                sy = scaleY * (size * inv);
                extentX = fabsf(px) - sx;
                extentY = fabsf(py) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                unsigned int color = PackColor(config->red * fade, config->green * fade, config->blue * fade, config->alpha * fade);

                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &p->pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, color, 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((ShineParticle *)node->data + node->first);
    }
    return 0;
}
