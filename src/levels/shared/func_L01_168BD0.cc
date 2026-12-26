/* func_L01_168BD0 -- 1960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a time step to every joint of a ribbon whose joints are relative to a matrix, and builds
 * its triangle strip: two points for each joint, to the left and to the right along its tangent,
 * between two copies of the end points with no colour. The two colours of the settings are mixed
 * by the age of the joint. Without room for a strip only the times are moved on. Returns the
 * number of vertices. Every point is built in a vector that is cleared before its three
 * coordinates are written, and it is then copied to the vector that is transformed.
 */

struct VEC3 {
    union {
        struct { float x, y, z; };
        float m[3];
    };
};

struct MATRIX4 {
    float m[4][4];
};

struct PAR_BlockNode {
    PAR_BlockNode *prev;                    /* 0x00 */
    PAR_BlockNode *next;                    /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
};

struct RIBBON_LinearSettings {
    int unk_00;
    float startWidth;                       /* 0x04 */
    float endWidth;                         /* 0x08 */
    unsigned int startColor;                /* 0x0C */
    unsigned int endColor;                  /* 0x10 */
    float scrollRate;                       /* 0x14 */
    float u0;                               /* 0x18 */
    float u1;                               /* 0x1C */
    float bias;                             /* 0x20 */
};

struct RIBBON_LinearMatrixOrientGroup {
    PAR_BlockNode node;                     /* 0x00 */
    unsigned short system;                  /* 0x10 */
    const RIBBON_LinearSettings *settings;  /* 0x14 */
    float timeStep;                         /* 0x18 */
    const MATRIX4 *matrix;                  /* 0x1C */
};

struct RIBBON_LinearJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 tangent;                           /* 0x10 */
    float width;                            /* 0x1C */
    float offset;                           /* 0x20 */
};

struct RIBBON_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
};

struct PAR_ParticleIterator {
    PAR_BlockNode *node;                    /* 0x00 */
    RIBBON_LinearJoint *joint;              /* 0x04 */
};

extern "C" {
float fabsf(float x);
void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
void RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(PAR_BlockNode *block, void *joint,
    const PAR_BlockNode *stop, int stride, int timeOffset, float step);
int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it,
    const RIBBON_LinearMatrixOrientGroup *group, int stride, int timeOffset);
extern "C" int func_L01_168BD0(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearMatrixOrientGroup *group);
}

#define COLOR_R(c) ((c) & 0xFF)
#define COLOR_G(c) (((c) >> 8) & 0xFF)
#define COLOR_B(c) (((c) >> 16) & 0xFF)
#define COLOR_A(c) (((c) >> 24) & 0xFF)

static inline float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static inline float Mix(const float &a, const float &b, float t)
{
    return (b - a) * t + a;
}

/* Blends the two colours of a gradient and packs the result. */
static inline unsigned int MixColor(float startR, float endR, float startG, float endG,
    float startB, float endB, float startA, float endA, float t)
{
    float r = Mix(endR, startR, t);
    float g = Mix(endG, startG, t);
    float b = Mix(endB, startB, t);
    float a = Mix(endA, startA, t);
    unsigned int color;

    color = ((int)a & 0xFF) << 24;
    color |= ((int)b & 0xFF) << 16;
    color |= ((int)g & 0xFF) << 8;
    color |= (int)r & 0xFF;
    return color;
}

/* Writes one vertex of a strip. */
#define SET_VERTEX(ptr, tu, tv, rgba, point) \
    do { \
        RIBBON_Vertex *vertex = (ptr); \
        vertex->u = (tu); \
        vertex->v = (tv); \
        vertex->color = (rgba); \
        vertex->pos.x = (point).x; \
        vertex->pos.y = (point).y; \
        vertex->pos.z = (point).z; \
    } while (0)

extern "C" int func_L01_168BD0(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearMatrixOrientGroup *group)
{
    PAR_ParticleIterator it;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(RIBBON_LinearJoint), 0))
        return 0;

    const RIBBON_LinearSettings *settings = group->settings;
    RIBBON_Vertex *end = &out[maxVerts - 1];
    float step = group->timeStep;
    PAR_BlockNode *node = it.node;
    RIBBON_LinearJoint *joint = it.joint;

    if (maxVerts < 4) {
        RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(node, joint, &group->node,
            sizeof(RIBBON_LinearJoint), 0, -step);
        return 0;
    }

    float startWidth = settings->startWidth;
    float endWidth = settings->endWidth;
    float startR = COLOR_R(settings->startColor);
    float endR = COLOR_R(settings->endColor);
    float startG = COLOR_G(settings->startColor);
    float endG = COLOR_G(settings->endColor);
    float startB = COLOR_B(settings->startColor);
    float endB = COLOR_B(settings->endColor);
    float startA = COLOR_A(settings->startColor);
    float endA = COLOR_A(settings->endColor);
    float scrollRate = settings->scrollRate;
    float u0 = settings->u0;
    float u1 = settings->u1;
    float left = settings->bias - 1.0f;
    float right = settings->bias + 1.0f;
    const MATRIX4 *matrix = group->matrix;
    RIBBON_Vertex *v = out;

    float time = Max(joint->time, 0.0f);
    float width = Mix(endWidth, startWidth, time) * joint->width;
    float side = left * width;
    float x = joint->position.x;
    float y = joint->position.y;
    float z = joint->position.z;
    float dx = joint->tangent.x;
    float dy = joint->tangent.y;
    float dz = joint->tangent.z;
    VEC3 localLeft;
    VEC3 first = { x + dx * side, y + dy * side, z + dz * side };
    localLeft = first;
    VEC3 worldRight;            /* the right point of the last joint also ends the strip */

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&worldRight, matrix, &localLeft);
    SET_VERTEX(v, 0.0f, 0.0f, 0, worldRight);
    v++;
    do {
        int count = node->count;
        int room = (end - v) / 2;

        if (room < count)
            count = room;

        RIBBON_LinearJoint *last = joint + count;

        for (; joint != last; joint++) {
            float time = Max(joint->time, 0.0f);
            float width = Mix(endWidth, startWidth, time) * joint->width;
            float scroll = joint->offset - scrollRate * time;
            float x = joint->position.x;
            float y = joint->position.y;
            float z = joint->position.z;
            float dx = joint->tangent.x;
            float dy = joint->tangent.y;
            float dz = joint->tangent.z;
            float leftSide = left * width;
            float rightSide = right * width;
            unsigned int color = MixColor(startR, endR, startG, endG, startB, endB, startA, endA, time);

            joint->time = time - step;

            VEC3 leftPoint = { x + dx * leftSide, y + dy * leftSide, z + dz * leftSide };
            localLeft = leftPoint;
            VEC3 localRight;
            VEC3 rightPoint = { x + dx * rightSide, y + dy * rightSide, z + dz * rightSide };
            localRight = rightPoint;
            VEC3 worldLeft;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&worldLeft, matrix, &localLeft);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&worldRight, matrix, &localRight);
            SET_VERTEX(v, u0, scroll, color, worldLeft);
            SET_VERTEX(v + 1, u1, scroll, color, worldRight);
            v += 2;
        }

        RIBBON_LinearJoint *rest = joint + (node->count - count);

        for (; joint != rest; joint++)
            joint->time -= step;
        node = node->next;
        if (node != &group->node)
            joint = (RIBBON_LinearJoint *)node->data + node->first;
    } while (node != &group->node);
    SET_VERTEX(v, 0.0f, 0.0f, 0, worldRight);
    v++;
    return v - out;
}
