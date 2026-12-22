/* ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3 -- 2104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits electric arcs between the two ends of a cylinder: every arc starts at a random point
 * around the far end and stops at a random point around the near end. The near points are
 * written to the given table when there is one, so that other effects can follow the arcs.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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

extern int rand(void);
extern float fabsf(float x);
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


/* Packs float channels into a color. */
static __inline__ unsigned int PackRGB(float red, float green, float blue)
{
    return ((int)blue << 16) | ((int)green << 8) | (int)red;
}

typedef struct Moby Moby;
typedef struct ElectricLineConfig ElectricLineConfig;

/* The cylinder around which the arcs are drawn. */
typedef struct ElectricLineCylinderParams {
    VEC3 origin;                            /* 0x00 */
    VEC3 axis;                              /* 0x0C */
    VEC3 side;                              /* 0x18 */
    float length;                           /* 0x24 */
    float minStartRadius;                   /* 0x28 */
    float maxStartRadius;                   /* 0x2C */
    float minEndRadius;                     /* 0x30 */
    float maxEndRadius;                     /* 0x34 */
} ElectricLineCylinderParams;

/* One arc. */
typedef struct ElectricLineEmitParams {
    VEC3 end;                               /* 0x00 */
    VEC3 start;                             /* 0x0C */
    float scale;                            /* 0x18 */
} ElectricLineEmitParams;

extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(int system, ElectricLineEmitParams *params, const ElectricLineConfig *config, Moby *moby);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* The point at the given distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *origin, const VEC3 *direction, float distance)
{
    out->x = origin->x + direction->x * distance;
    out->y = origin->y + direction->y * distance;
    out->z = origin->z + direction->z * distance;
}

/* Same, for a direction that is replaced by the point. */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

void ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(int system, ElectricLineCylinderParams *cylinder, const ElectricLineConfig *config, int count, Moby *moby, VEC3 *points)
{
    VEC3 far;
    VEC3 end;
    VEC3 start;
    int i;

    PointAlong(&far, &cylinder->origin, &cylinder->axis, cylinder->length);
    for (i = 0; i < count; i++) {
        ElectricLineEmitParams params;

        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&end, &cylinder->side, &cylinder->axis, RandomRange(-3.14159265f, 3.14159265f));
        AddScaled(&end, &far, &end, RandomRange(cylinder->minEndRadius, cylinder->maxEndRadius));
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&start, &cylinder->side, &cylinder->axis, RandomRange(-3.14159265f, 3.14159265f));
        AddScaled(&start, &cylinder->origin, &start, RandomRange(cylinder->minStartRadius, cylinder->maxStartRadius));
        if (points) {
            CopyVec3(&points[i], &start);
        }
        CopyVec3(&params.start, &start);
        CopyVec3(&params.end, &end);
        params.scale = 1.0f;
        ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(system, &params, config, moby);
    }
}

/* The particle systems that follow in the original file, one per level. */
typedef struct BootFireConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
    char pad_14[0x14];
    float drag;                             /* 0x28 */
    char pad_2C[0x8];
    unsigned int opacity;                   /* 0x34 */
    float red, green, blue;                 /* 0x38 */
} BootFireConfig;

typedef struct BootFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const BootFireConfig *config;           /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
    const MATRIX4 *space;                   /* 0x34 */
} BootFireParticle;

static int func_L15_138EC8(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
        BootFireParticle *p = (BootFireParticle *)node->data + node->first;
        BootFireParticle *end = p + node->count;

        do {
            const BootFireConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz;
            const MATRIX4 *space;
            float wx, wy, wz;
            float c, s, ds, dc, cosA, sinA;
            float half;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x * config->drag;
            vy = p->velocity.y * config->drag;
            vz = p->velocity.z * config->drag;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->velocity.x = vx;
            p->velocity.z = vz;
            p->velocity.y = vy;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            space = p->space;
            wx = px * space->m[0][0] + py * space->m[1][0] + pz * space->m[2][0] + space->m[3][0];
            wy = px * space->m[0][1] + py * space->m[1][1] + pz * space->m[2][1] + space->m[3][1];
            wz = px * space->m[0][2] + py * space->m[1][2] + pz * space->m[2][2] + space->m[3][2];
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = life * config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(wx, wy, wz, cosA, sinA, half, next);
            color = PackRGB(config->red * life, config->green * life, config->blue * life) | config->opacity;
            pos.x = wx;
            pos.y = wy;
            pos.z = wz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                0.05f, 0.05f, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((BootFireParticle *)node->data + node->first);
    }
    return 0;
}
