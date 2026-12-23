/* RIBBON_TransformAllJoints__FP30RIBBON_LinearMatrixOrientGroupPC7MATRIX4 -- 2080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms the joints of a matrix oriented ribbon, and builds the triangle strip
 * of such a ribbon, turned towards the camera.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct PAR_BlockNode {
    struct PAR_BlockNode *prev;             /* 0x00 */
    struct PAR_BlockNode *next;             /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_BlockNode;

typedef struct RIBBON_LinearSettings {
    int unk_00;
    float startWidth;                       /* 0x04 */
    float endWidth;                         /* 0x08 */
    unsigned int startColor;                /* 0x0C */
    unsigned int endColor;                  /* 0x10 */
    float startV;                           /* 0x14 */
    float endV;                             /* 0x18 */
    float u0;                               /* 0x1C */
    float u1;                               /* 0x20 */
    float bias;                             /* 0x24 */
} RIBBON_LinearSettings;

typedef struct RIBBON_LinearMatrixOrientGroup {
    PAR_BlockNode node;                     /* 0x00 */
    unsigned short system;                  /* 0x10 */
    const RIBBON_LinearSettings *settings;  /* 0x14 */
    float timeStep;                         /* 0x18 */
} RIBBON_LinearMatrixOrientGroup;

typedef struct RIBBON_LinearJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 tangent;                           /* 0x10 */
    float width;                            /* 0x1C */
} RIBBON_LinearJoint;

typedef struct RIBBON_View {
    char pad_00[0x60];
    VEC3 direction;                         /* 0x60 */
} RIBBON_View;

typedef struct RIBBON_DrawContext {
    const RIBBON_View *view;                /* 0x00 */
} RIBBON_DrawContext;

typedef struct RIBBON_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} RIBBON_Vertex;

typedef struct PAR_ParticleIterator {
    PAR_BlockNode *node;                    /* 0x00 */
    RIBBON_LinearJoint *joint;              /* 0x04 */
} PAR_ParticleIterator;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it,
    const RIBBON_LinearMatrixOrientGroup *group, int stride, int timeOffset);

extern void RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(PAR_BlockNode *block, void *joint,
    const PAR_BlockNode *stop, int stride, int timeOffset, float step);
extern void func_L01_1749C8(RIBBON_LinearMatrixOrientGroup *group, const MATRIX4 *transform);

#define COLOR_R(c) ((c) & 0xFF)
#define COLOR_G(c) (((c) >> 8) & 0xFF)
#define COLOR_B(c) (((c) >> 16) & 0xFF)
#define COLOR_A(c) (((c) >> 24) & 0xFF)

static __inline__ float Max(float a, float b)
{
    float distance = fabsf(b - a);

    return (a + b + distance) * 0.5f;
}

static __inline__ float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static __inline__ float LengthSq(float x, float y, float z)
{
    return x * x + y * y + z * z;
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

/* The cross product of the view direction and a joint's tangent. */
#define CROSS(ox, oy, oz, ax, ay, az, bx, by, bz) \
    { \
        (ox) = (ay) * (bz) - (az) * (by); \
        (oy) = (az) * (bx) - (ax) * (bz); \
        (oz) = (ax) * (by) - (ay) * (bx); \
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

int func_L01_169490(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearMatrixOrientGroup *group,
    const RIBBON_DrawContext *context);

void RIBBON_TransformAllJoints__FP30RIBBON_LinearMatrixOrientGroupPC7MATRIX4(RIBBON_LinearMatrixOrientGroup *group, const MATRIX4 *transform)
{
    func_L01_1749C8(group, transform);
}

/* Builds the strip of a ribbon that faces the camera; returns the number of vertices. */
int func_L01_169490(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearMatrixOrientGroup *group,
    const RIBBON_DrawContext *context)
{
    PAR_ParticleIterator it;
    const RIBBON_LinearSettings *settings;
    PAR_BlockNode *node;
    RIBBON_LinearJoint *joint;
    RIBBON_Vertex *v, *end;
    float step;
    float startWidth, endWidth;
    float startR, endR, startG, endG, startB, endB, startA, endA;
    float startV, endV, u0, u1, left, right, viewX, viewY, viewZ;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(RIBBON_LinearJoint), 0)) {
        return 0;
    }
    settings = group->settings;
    step = group->timeStep;
    node = it.node;
    joint = it.joint;
    end = &out[maxVerts - 1];
    if (maxVerts < 4) {
        RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(node, joint, &group->node,
            sizeof(RIBBON_LinearJoint), 0, -step);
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
    startV = settings->startV;
    endV = settings->endV;
    u0 = settings->u0;
    u1 = settings->u1;
    left = settings->bias - 1.0f;
    right = settings->bias + 1.0f;
    viewX = context->view->direction.x;
    viewY = context->view->direction.y;
    viewZ = context->view->direction.z;

    v = out;
    {
        float time, width, side, sideX, sideY, sideZ, tx, ty, tz, lengthSq, x, y, z, px, py, pz;

        time = Max(joint->time, 0.0f);
        tx = joint->tangent.x;
        ty = joint->tangent.y;
        tz = joint->tangent.z;
        CROSS(sideX, sideY, sideZ, viewX, viewY, viewZ, tx, ty, tz);
        lengthSq = LengthSq(sideX, sideY, sideZ);
        px = joint->position.x;
        py = joint->position.y;
        pz = joint->position.z;
        width = Mix(&endWidth, &startWidth, time) * joint->width;
        if (lengthSq > 0.001f * 0.001f) {
            width /= sqrtf(lengthSq);
        }
        side = left * width;
        x = px + sideX * side;
        y = py + sideY * side;
        z = pz + sideZ * side;
        SET_VERTEX(v, 0.0f, 0.0f, 0, x, y, z);
    }
    v++;

    {
        float x0, y0, z0, x1, y1, z1;
        int count, room;

        while (1) {
            RIBBON_LinearJoint *last, *rest;

            count = node->count;
            room = (end - v) / 2;
            if (room < count) {
                count = room;
            }
            last = joint + count;
            for (; joint != last; joint++) {
                float time, width, side0, side1, sideX, sideY, sideZ, tx, ty, tz, lengthSq, x, y, z, scroll;
                unsigned int color;

                time = Max(joint->time, 0.0f);
                tx = joint->tangent.x;
                ty = joint->tangent.y;
                tz = joint->tangent.z;
                CROSS(sideX, sideY, sideZ, viewX, viewY, viewZ, tx, ty, tz);
                lengthSq = LengthSq(sideX, sideY, sideZ);
                x = joint->position.x;
                y = joint->position.y;
                z = joint->position.z;
                width = Mix(&endWidth, &startWidth, time) * joint->width;
                scroll = Mix(&endV, &startV, time);
                color = MixColor(startR, endR, startG, endG, startB, endB, startA, endA, time);
                joint->time = time - step;
                if (lengthSq > 0.001f * 0.001f) {
                    width /= sqrtf(lengthSq);
                }
                side0 = left * width;
                x0 = x + sideX * side0;
                y0 = y + sideY * side0;
                z0 = z + sideZ * side0;
                side1 = right * width;
                x1 = x + sideX * side1;
                y1 = y + sideY * side1;
                z1 = z + sideZ * side1;
                SET_VERTEX(v, u0, scroll, color, x0, y0, z0);
                SET_VERTEX(v + 1, u1, scroll, color, x1, y1, z1);
                v += 2;
            }
            rest = joint + (node->count - count);
            for (; joint != rest; joint++) {
                joint->time -= step;
            }
            node = node->next;
            if (node == &group->node) {
                break;
            }
            joint = (RIBBON_LinearJoint *)node->data + node->first;
        }
        SET_VERTEX(v, 0.0f, 0.0f, 0, x1, y1, z1);
        v++;
    }
    return v - out;
}
