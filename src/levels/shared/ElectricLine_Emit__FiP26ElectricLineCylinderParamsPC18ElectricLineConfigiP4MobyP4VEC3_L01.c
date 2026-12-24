/* ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3 -- 1856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits electric arcs between the two ends of a cylinder: every arc starts at a random point
 * around the far end and stops at a random point around the near end. The near points are
 * written to the given table when there is one, so that other effects can follow the arcs.
 * The second routine updates and draws the particles of the system declared next in the module;
 * its size is set to one for every particle and always overwritten before the drawing, as the
 * retail code does.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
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


/* The view of the frame. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One corner of a sprite in the display lists. */
typedef struct PAR_Vertex {
    int words[4];
} PAR_Vertex;

/* The colours and sizes of a swarm: when born, when grown and at the end. */
typedef struct SwarmConfig {
    unsigned int colors[3];                 /* 0x00 */
    float sizes[3];                         /* 0x0C */
} SwarmConfig;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
    char pad_12[2];
    VEC3 center;                            /* 0x14 */
    float radius;                           /* 0x20 */
    const SwarmConfig *config;              /* 0x24 */
} PAR_Group;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);


typedef struct SwarmParticle {
    VEC3 direction;                         /* 0x00 */
    float time;                             /* 0x0C */
    float growRate;                         /* 0x10 */
    float fadeRate;                         /* 0x14 */
    float startRadius;                      /* 0x18 */
    float cosA, sinA;                       /* 0x1C */
    float cosStep, sinStep;                 /* 0x24 */
    unsigned char grown;                    /* 0x2C */
} SwarmParticle;

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* Moves and draws the particles that gather on a sphere, then fade in place. */
static int func_L01_143488(PAR_Vertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PAR_Vertex *vertexEnd = vertices + vertexCount;
    const SwarmConfig *config = group->config;
    unsigned int size = context->width | (context->height << 16);
    float centerX = group->center.x;
    float centerY = group->center.y;
    float centerZ = group->center.z;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        SwarmParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - vertices < node->count * 6) {
            node->count = (vertexEnd - vertices) / 6;
            if (node->count == 0)
                continue;
        }
        p = (SwarmParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float half = 1.0f;
            float x, y, z, c, s, dc, ds, cosA, sinA;
            unsigned int color;
            VEC3 pos;

            if (p->grown) {
                float time = p->time + p->fadeRate;

                p->time = time;
                if (time >= 1.0f) {
                    *p = *--end;
                    continue;
                }
                x = p->direction.x * group->radius + centerX;
                y = p->direction.y * group->radius + centerY;
                z = p->direction.z * group->radius + centerZ;
                half = Lerp(config->sizes[1], config->sizes[2], time);
                color = MU_LerpColor__FUiUif(config->colors[1], config->colors[2], time);
            } else {
                float time = p->time + p->growRate;

                p->time = time;
                if (time >= 1.0f) {
                    p->time = 0.0f;
                    p->grown = 1;
                    x = p->direction.x * group->radius + centerX;
                    y = p->direction.y * group->radius + centerY;
                    z = p->direction.z * group->radius + centerZ;
                    half = Lerp(config->sizes[1], config->sizes[2], 0.0f);
                    color = MU_LerpColor__FUiUif(config->colors[1], config->colors[2], 0.0f);
                } else {
                    float radius = Lerp(p->startRadius, group->radius, time);

                    x = p->direction.x * radius + centerX;
                    y = p->direction.y * radius + centerY;
                    z = p->direction.z * radius + centerZ;
                    half = Lerp(config->sizes[0], config->sizes[1], time);
                    color = MU_LerpColor__FUiUif(config->colors[0], config->colors[1], time);
                }
            }
            c = p->cosA;
            s = p->sinA;
            dc = p->cosStep;
            ds = p->sinStep;
            cosA = c * dc - s * ds;
            sinA = s * dc + c * ds;
            p->cosA = cosA;
            p->sinA = sinA;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)(size & 0xFFFF) / (float)context->width,
                0.0f / (float)context->height, (float)((size >> 16) & 0xFFFF) / (float)context->height);
            p++;
        } while (p != end);
        node->count = end - ((SwarmParticle *)node->data + node->first);
    }
    return 0;
}
