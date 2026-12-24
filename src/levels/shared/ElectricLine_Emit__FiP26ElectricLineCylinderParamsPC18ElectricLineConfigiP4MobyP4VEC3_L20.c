/* ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3 -- 1928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits electric arcs between the two ends of a cylinder: every arc starts at a random point
 * around the far end and stops at a random point around the near end. The near points are
 * written to the given table when there is one, so that other effects can follow the arcs.
 * The second routine updates and draws the particles of the system declared next in the module.
 * Its rotation of the position computes z from the y that was already rotated, as the retail code does.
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


typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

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

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

typedef struct SpiralParticle {
    const MATRIX4 *space;                   /* 0x00 */
    float cosA, sinA;                       /* 0x04 */
    VEC3 previous;                          /* 0x0C */
    float life;                             /* 0x18 */
    float decay;                            /* 0x1C */
    float reach;                            /* 0x20 */
    float bend;                             /* 0x24 */
    float width, widthStep;                 /* 0x28 */
    float height, heightStep;               /* 0x30 */
    float sinStep, cosStep;                 /* 0x38 */
    unsigned int fromColor, toColor;        /* 0x40 */
    float blend, blendStep;                 /* 0x48 */
} SpiralParticle;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Moves the particles along a spiral that closes on its axis, and draws each one
 * stretched along its movement on the screen. */
static int func_L20_0F7FB0(PAR_Vertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PAR_Vertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *render = context->render;
    float rightX = render->view[0][0];
    float rightY = render->view[0][1];
    float rightZ = render->view[0][2];
    float upX = render->view[1][0];
    float upY = render->view[1][1];
    float upZ = render->view[1][2];
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        SpiralParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - vertices < node->count * 6) {
            node->count = (vertexEnd - vertices) / 6;
            if (node->count == 0)
                continue;
        }
        p = (SpiralParticle *)node->data + node->first;
        end = p + node->count;
        do {
            float life = p->life - p->decay;
            VEC3 pos;
            VEC3 move;
            VEC3 center;
            float t, c, s, y, z, length, inv, cosA, sinA, halfW, halfH;
            unsigned int color;

            p->life = life;
            if (life <= 0.0f) {
                *p = *--end;
                continue;
            }
            t = life * p->reach;
            pos.x = -p->bend * (t * t);
            pos.y = p->cosA * p->life;
            pos.z = p->sinA * p->life;
            s = p->sinStep;
            c = p->cosStep;
            pos.y = c * pos.y - s * pos.z;
            pos.z = c * pos.z + s * pos.y;
            y = p->cosA;
            z = p->sinA;
            p->cosA = c * y - s * z;
            p->sinA = c * z + s * y;
            Subtract(&move, &pos, &p->previous);
            p->previous.x = pos.x;
            p->previous.y = pos.y;
            p->previous.z = pos.z;
            p->blend += p->blendStep;
            color = MU_LerpColor__FUiUif(p->fromColor, p->toColor, p->blend);
            p->width += p->widthStep;
            p->height += p->heightStep;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->space, &pos);
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&move, p->space, &move);
            length = sqrtf(move.x * move.x + move.y * move.y + move.z * move.z);
            inv = 1.0f / length;
            halfW = p->width * length;
            halfH = p->height * length;
            cosA = inv * (move.x * rightX + move.y * rightY + move.z * rightZ);
            sinA = inv * (move.x * upX + move.y * upY + move.z * upZ);
            CopyVec3(&center, &pos);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &center, PAR_GetSystemMaterial__Fi(group->system),
                halfW, halfH, color, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            p++;
        } while (p != end);
        node->count = end - ((SpiralParticle *)node->data + node->first);
    }
    return 0;
}
