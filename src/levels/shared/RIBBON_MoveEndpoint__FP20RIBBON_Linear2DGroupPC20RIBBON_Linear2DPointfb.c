/* RIBBON_MoveEndpoint__FP20RIBBON_Linear2DGroupPC20RIBBON_Linear2DPointfb -- 1868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the end of a 2D ribbon to a point. The unit also holds the function
 * that builds the triangle strip of a flat ribbon, all of whose joints are
 * widened along one direction.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct PAR_BlockNode {
    struct PAR_BlockNode *prev;             /* 0x00 */
    struct PAR_BlockNode *next;             /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_BlockNode;

struct RIBBON_Linear2DGroup;
struct RIBBON_Linear2DPoint;

typedef struct RIBBON_Linear2DSettings {
    int unk_00;
    float startWidth;                       /* 0x04 */
    float endWidth;                         /* 0x08 */
    unsigned int startColor;                /* 0x0C */
    unsigned int endColor;                  /* 0x10 */
    float v0;                               /* 0x14 */
    float v1;                               /* 0x18 */
    float u0;                               /* 0x1C */
    float u1;                               /* 0x20 */
    float bias;                             /* 0x24 */
} RIBBON_Linear2DSettings;

typedef struct RIBBON_Linear2DFlatGroup {
    PAR_BlockNode node;                     /* 0x00 */
    unsigned short system;                  /* 0x10 */
    const RIBBON_Linear2DSettings *settings; /* 0x14 */
    float timeStep;                         /* 0x18 */
} RIBBON_Linear2DFlatGroup;

typedef struct RIBBON_Linear2DJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 direction;                         /* 0x10 */
    float width;                            /* 0x1C */
} RIBBON_Linear2DJoint;

typedef struct RIBBON_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} RIBBON_Vertex;

typedef struct PAR_ParticleIterator {
    PAR_BlockNode *node;                    /* 0x00 */
    RIBBON_Linear2DJoint *joint;            /* 0x04 */
} PAR_ParticleIterator;

typedef struct PAR_UpdateAndTesselateContext {
    const struct Camera *camera;            /* 0x00 */
} PAR_UpdateAndTesselateContext;

struct Camera {
    char pad_00[0x60];
    VEC3 forward;                           /* 0x60 */
};

extern float sqrtf(float x);
extern float fabsf(float x);
extern void RIBBON_MoveEndpointTemplate__H1Z20RIBBON_Linear2DGroup_PX01PCQ2X019PointTypefb_v(struct RIBBON_Linear2DGroup *group,
    const struct RIBBON_Linear2DPoint *point, float value, int flag);
extern void RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(PAR_BlockNode *block, void *joint,
    const PAR_BlockNode *stop, int stride, int timeOffset, float step);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it,
    const RIBBON_Linear2DFlatGroup *group, int stride, int timeOffset);

#define COLOR_R(c) ((c) & 0xFF)
#define COLOR_G(c) (((c) >> 8) & 0xFF)
#define COLOR_B(c) (((c) >> 16) & 0xFF)
#define COLOR_A(c) (((c) >> 24) & 0xFF)

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

/* A coordinate moved along a direction. */
static __inline__ float Offset(float start, float direction, float distance)
{
    return start + direction * distance;
}

/* Blends the two colours of a gradient and packs the result. */
static __inline__ unsigned int MixColor(float startR, float endR, float startG, float endG,
    float startB, float endB, float startA, float endA, float t)
{
    float r = Mix(&endR, &startR, t);
    float g = Mix(&endG, &startG, t);
    float b = Mix(&endB, &startB, t);
    float a = Mix(&endA, &startA, t);
    unsigned int color;

    color = ((int)a & 0xFF) << 24;
    color |= ((int)b & 0xFF) << 16;
    color |= ((int)g & 0xFF) << 8;
    color |= (int)r & 0xFF;
    return color;
}

/* Writes one vertex of a strip. */
#define SET_VERTEX(ptr, tu, tv, rgba, px, py, pz) \
    do { \
        RIBBON_Vertex *vertex = (ptr); \
        vertex->u = (tu); \
        vertex->v = (tv); \
        vertex->color = (rgba); \
        vertex->pos.x = (px); \
        vertex->pos.y = (py); \
        vertex->pos.z = (pz); \
    } while (0)

void RIBBON_MoveEndpoint__FP20RIBBON_Linear2DGroupPC20RIBBON_Linear2DPointfb(struct RIBBON_Linear2DGroup *group,
    const struct RIBBON_Linear2DPoint *point, float value, int flag)
{
    RIBBON_MoveEndpointTemplate__H1Z20RIBBON_Linear2DGroup_PX01PCQ2X019PointTypefb_v(group, point, value, flag);
}

/* Builds the strip of a flat ribbon; returns the number of vertices. */
int func_L01_169E28(RIBBON_Vertex *out, int maxVerts, RIBBON_Linear2DFlatGroup *group,
    const PAR_UpdateAndTesselateContext *context)
{
    PAR_ParticleIterator it;
    const RIBBON_Linear2DSettings *settings;
    PAR_BlockNode *node;
    RIBBON_Linear2DJoint *joint;
    RIBBON_Vertex *v, *end;
    float step;
    float startWidth, endWidth;
    float startR, endR, startG, endG, startB, endB, startA, endA;
    float v0, v1, u0, u1, left, right, scale;
    float sideX, sideY, sideZ;
    int count, room;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(RIBBON_Linear2DJoint), 0)) {
        return 0;
    }
    settings = group->settings;
    step = group->timeStep;
    node = it.node;
    joint = it.joint;
    end = &out[maxVerts - 1];
    if (maxVerts < 4) {
        RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(node, joint, &group->node,
            sizeof(RIBBON_Linear2DJoint), 0, -step);
        return 0;
    }
    startWidth = settings->startWidth;
    endWidth = settings->endWidth;
    startR = COLOR_R(settings->startColor);
    endR = COLOR_R(settings->endColor);
    startG = COLOR_G(settings->startColor);
    endG = COLOR_G(settings->endColor);
    startB = COLOR_B(settings->startColor);
    endB = COLOR_B(settings->endColor);
    startA = COLOR_A(settings->startColor);
    endA = COLOR_A(settings->endColor);
    v0 = settings->v0;
    v1 = settings->v1;
    u0 = settings->u0;
    u1 = settings->u1;
    left = settings->bias - 1.0f;
    right = settings->bias + 1.0f;

    v = out;
    {
        const struct Camera *camera = context->camera;
        float time = Max(joint->time, 0.0f);
        float width = Mix(&endWidth, &startWidth, time) * joint->width;
        float x = joint->position.x;
        float y = joint->position.y;
        float z = joint->position.z;
        float fx = camera->forward.x;
        float fy = camera->forward.y;
        float fz = camera->forward.z;
        float dx = joint->direction.x;
        float dy = joint->direction.y;
        float dz = joint->direction.z;
        float side, lengthSq;

        sideX = fy * dz - fz * dy;
        sideY = fz * dx - fx * dz;
        sideZ = fx * dy - fy * dx;
        lengthSq = sideX * sideX + sideY * sideY + sideZ * sideZ;
        scale = 1.0f;
        if (lengthSq > 0.001f * 0.001f) {
            scale /= sqrtf(lengthSq);
        }
        side = left * width;
        {
            float x0 = Offset(x, sideX, side);
            float y0 = Offset(y, sideY, side);
            float z0 = Offset(z, sideZ, side);

            SET_VERTEX(v, 0.0f, 0.0f, 0, x0, y0, z0);
        }
    }
    v++;

    {
        float x1, y1, z1;

        do {
            RIBBON_Linear2DJoint *last, *rest;

            count = node->count;
            room = (end - v) / 2;
            if (room < count) {
                count = room;
            }
            last = joint + count;
            for (; joint != last; joint++) {
                float time = Max(joint->time, 0.0f);
                float width = Mix(&endWidth, &startWidth, time) * joint->width * scale;
                float scroll = Mix(&v1, &v0, time);
                float x = joint->position.x;
                float y = joint->position.y;
                float z = joint->position.z;
                float side0 = left * width;
                float side1 = right * width;
                unsigned int color;
                float x0, y0, z0;

                joint->time = time - step;
                x0 = Offset(x, sideX, side0);
                y0 = Offset(y, sideY, side0);
                z0 = Offset(z, sideZ, side0);
                x1 = Offset(x, sideX, side1);
                y1 = Offset(y, sideY, side1);
                z1 = Offset(z, sideZ, side1);
                color = MixColor(startR, endR, startG, endG, startB, endB, startA, endA, time);
                SET_VERTEX(v, u0, scroll, color, x0, y0, z0);
                SET_VERTEX(v + 1, u1, scroll, color, x1, y1, z1);
                v += 2;
            }
            rest = joint + (node->count - count);
            for (; joint != rest; joint++) {
                joint->time -= step;
            }
            node = node->next;
            if (node != &group->node) {
                joint = (RIBBON_Linear2DJoint *)node->data + node->first;
            }
        } while (node != &group->node);
        SET_VERTEX(v, 0.0f, 0.0f, 0, x1, y1, z1);
        v++;
    }
    return v - out;
}

