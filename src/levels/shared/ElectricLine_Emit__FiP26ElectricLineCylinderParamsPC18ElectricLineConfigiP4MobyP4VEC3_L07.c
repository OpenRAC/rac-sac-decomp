/* ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3 -- 1996 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits electric arcs between the two ends of a cylinder: every arc starts at a random point
 * around the far end and stops at a random point around the near end. The near points are
 * written to the given table when there is one, so that other effects can follow the arcs.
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

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);

/* The same with the screen center and the depth column, for the systems that write their sprites themselves. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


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
/* One corner of a sprite without color, in the layout of the display lists. */
typedef struct PlainVertex {
    unsigned short u, v;                    /* 0x00: in texels */
    short x, y, z;                          /* 0x04 */
} PlainVertex;

static __inline__ void SetPlainVertex(PlainVertex *vertex, int u, int v, int x, int y, int z)
{
    do {
        vertex->u = u;
        vertex->v = v;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
    } while (0);
}

typedef struct GlintConfig {
    char pad_00[0x4];
    float size;                             /* 0x04 */
    float pull;                             /* 0x08: how far the sprite is moved toward the camera */
    float decay;                            /* 0x0C */
} GlintConfig;

typedef struct GlintParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GlintConfig *config;              /* 0x10 */
} GlintParticle;

static int func_L07_1351D8(PlainVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PlainVertex *v = vertices;
    PlainVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width, height;
    float eyeX, eyeY, eyeZ, centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    eyeX = view->view[3][0];
    eyeY = view->view[3][1];
    eyeZ = view->view[3][2];
    LOAD_FULL_VIEW(view);
    height = context->height;
    width = context->width;
    for (node = group->next; node != group; node = node->next) {
        GlintParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 2) {
            node->count = (vertexEnd - v) / 2;
            if (node->count == 0)
                continue;
        }
        p = (GlintParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const GlintConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz, toEyeX, toEyeY, toEyeZ, distance, half;
            int x0, y0, x1, y1, depth;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            p->life = life;
            toEyeX = eyeX - px;
            toEyeY = eyeY - py;
            toEyeZ = eyeZ - pz;
            distance = toEyeX * toEyeX + toEyeY * toEyeY + toEyeZ * toEyeZ;
            if (distance > 9.5367432e-7f) {
                float pull = config->pull * (1.0f / sqrtf(distance));

                px += toEyeX * pull;
                py += toEyeY * pull;
                pz += toEyeZ * pull;
            }
            half = config->size;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                scaled = half * inv;
                relZ = z * inv;
                relX = x * inv;
                relY = y * inv;
                halfW = scaleX * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                halfH = scaleY * scaled;
                x0 = (int)(screenX - halfW);
                y0 = (int)(screenY - halfH);
                x1 = (int)(screenX + halfW);
                y1 = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            do {
                SetPlainVertex(&v[0], 0, 0, x0, y0, depth);
                SetPlainVertex(&v[1], width, height, x1, y1, depth);
            } while (0);
            v += 2;
next:
            p++;
        } while (p != end);
        node->count = end - ((GlintParticle *)node->data + node->first);
    }
    return v - vertices;
}
