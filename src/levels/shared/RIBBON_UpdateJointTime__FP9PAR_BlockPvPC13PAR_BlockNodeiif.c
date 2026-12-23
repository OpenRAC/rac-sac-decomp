/* RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif -- 4032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a time step to every joint of a ribbon, and builds the triangle strips
 * of the linear ribbons: one in world space, which can be pulled towards the
 * camera, and one whose joints are relative to the position of the group.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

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
    float scrollRate;                       /* 0x14 */
    float u0;                               /* 0x18 */
    float u1;                               /* 0x1C */
    float bias;                             /* 0x20 */
    float cameraPull;                       /* 0x24 */
} RIBBON_LinearSettings;

typedef struct RIBBON_LinearGroup {
    PAR_BlockNode node;                     /* 0x00 */
    unsigned short system;                  /* 0x10 */
    const RIBBON_LinearSettings *settings;  /* 0x14 */
    float timeStep;                         /* 0x18 */
    VEC3 origin;                            /* 0x1C */
} RIBBON_LinearGroup;

typedef struct RIBBON_LinearJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 tangent;                           /* 0x10 */
    float width;                            /* 0x1C */
    float offset;                           /* 0x20 */
} RIBBON_LinearJoint;

typedef struct RIBBON_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} RIBBON_Vertex;

typedef struct PAR_ParticleIterator {
    PAR_BlockNode *node;                    /* 0x00 */
    RIBBON_LinearJoint *joint;              /* 0x04 */
} PAR_ParticleIterator;

extern float g_cam_worldMat[4][4];
extern float sqrtf(float x);
extern float fabsf(float x);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it,
    const RIBBON_LinearGroup *group, int stride, int timeOffset);

#define COLOR_R(c) ((c) & 0xFF)
#define COLOR_G(c) (((c) >> 8) & 0xFF)
#define COLOR_B(c) (((c) >> 16) & 0xFF)
#define COLOR_A(c) (((c) >> 24) & 0xFF)

static __inline__ int IsZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

/* True when a distance is large enough to matter. */
static __inline__ int IsNonZero(float x)
{
    return !(fabsf(x) <= 0.00001f);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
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

/* Moves a point towards the eye by the pull distance. */
#define PULL_TO_EYE(px, py, pz) \
    { \
        float dx = eyeX - (px); \
        float dy = eyeY - (py); \
        float dz = eyeZ - (pz); \
        float lengthSq = LengthSq(dx, dy, dz); \
        unsigned char atEye = IsZero(lengthSq); \
        if (!atEye) { \
            float scale = pull / sqrtf(lengthSq); \
            (px) += dx * scale; \
            (py) += dy * scale; \
            (pz) += dz * scale; \
        } \
    }

int RIBBON_BuildLinear(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearGroup *group);
int RIBBON_BuildLinearLocalPos(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearGroup *group);

void RIBBON_UpdateJointTime__FP9PAR_BlockPvPC13PAR_BlockNodeiif(PAR_BlockNode *block, void *joint,
    const PAR_BlockNode *stop, int stride, int timeOffset, float step)
{
    char *p = joint;
    char *end;

    for (;;) {
        end = p + block->count * stride;
        for (; p != end; p += stride) {
            *(float *)(p + timeOffset) += step;
        }
        block = block->next;
        if (block == stop) {
            return;
        }
        p = (char *)block->data + block->first * stride;
    }
}

/* Builds the strip of a world space ribbon; returns the number of vertices. */
int RIBBON_BuildLinear(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearGroup *group)
{
    PAR_ParticleIterator it;
    const RIBBON_LinearSettings *settings;
    PAR_BlockNode *node;
    RIBBON_LinearJoint *joint;
    RIBBON_Vertex *v, *end;
    float step;
    float startWidth, endWidth;
    float startR, endR, startG, endG, startB, endB, startA, endA;
    float scrollRate, u0, u1, left, right, eyeX, eyeY, eyeZ, pull;
    float x0, y0, z0, x1, y1, z1;
    int pulled, count, room;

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
    scrollRate = settings->scrollRate;
    u0 = settings->u0;
    u1 = settings->u1;
    left = settings->bias - 1.0f;
    right = settings->bias + 1.0f;
    eyeX = g_cam_worldMat[3][0];
    eyeY = g_cam_worldMat[3][1];
    eyeZ = g_cam_worldMat[3][2];
    pull = settings->cameraPull;
    pulled = IsNonZero(pull);

    v = out;
    {
        float time, width, side, x, y, z;

        time = Max(joint->time, 0.0f);
        width = Mix(&endWidth, &startWidth, time) * joint->width;
        side = left * width;
        x = joint->position.x + joint->tangent.x * side;
        y = joint->position.y + joint->tangent.y * side;
        z = joint->position.z + joint->tangent.z * side;
        if (pulled) {
            PULL_TO_EYE(x, y, z);
        }
        SET_VERTEX(v, 0.0f, 0.0f, 0, x, y, z);
    }
    v++;

    do {
        RIBBON_LinearJoint *last, *rest;

        count = node->count;
        room = (end - v) / 2;
        if (room < count) {
            count = room;
        }
        last = joint + count;
        for (; joint != last; joint++) {
            float time, width, side0, side1, scroll;
            unsigned int color;

            time = Max(joint->time, 0.0f);
            scroll = joint->offset - scrollRate * time;
            width = Mix(&endWidth, &startWidth, time) * joint->width;
            side0 = left * width;
            x0 = joint->position.x + joint->tangent.x * side0;
            y0 = joint->position.y + joint->tangent.y * side0;
            z0 = joint->position.z + joint->tangent.z * side0;
            side1 = right * width;
            x1 = joint->position.x + joint->tangent.x * side1;
            y1 = joint->position.y + joint->tangent.y * side1;
            z1 = joint->position.z + joint->tangent.z * side1;
            color = MixColor(startR, endR, startG, endG, startB, endB, startA, endA, time);
            joint->time = time - step;
            if (pulled) {
                PULL_TO_EYE(x0, y0, z0);
                PULL_TO_EYE(x1, y1, z1);
            }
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
            joint = (RIBBON_LinearJoint *)node->data + node->first;
        }
    } while (node != &group->node);
    SET_VERTEX(v, 0.0f, 0.0f, 0, x1, y1, z1);
    v++;
    return v - out;
}

/* Builds the strip of a ribbon whose joints are relative to its group; returns
 * the number of vertices. */
int RIBBON_BuildLinearLocalPos(RIBBON_Vertex *out, int maxVerts, RIBBON_LinearGroup *group)
{
    PAR_ParticleIterator it;
    const RIBBON_LinearSettings *settings;
    PAR_BlockNode *node;
    RIBBON_LinearJoint *joint;
    RIBBON_Vertex *v, *end;
    float step;
    float startWidth, endWidth;
    float startR, endR, startG, endG, startB, endB, startA, endA;
    float scrollRate, u0, u1, left, right;
    float x0, y0, z0, x1, y1, z1;
    int count, room;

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
    scrollRate = settings->scrollRate;
    u0 = settings->u0;
    u1 = settings->u1;
    left = settings->bias - 1.0f;
    right = settings->bias + 1.0f;

    v = out;
    {
        float time, width, side, x, y, z;

        x = joint->position.x + group->origin.x;
        y = joint->position.y + group->origin.y;
        z = joint->position.z + group->origin.z;
        time = Max(joint->time, 0.0f);
        width = Mix(&endWidth, &startWidth, time) * joint->width;
        side = left * width;
        x += joint->tangent.x * side;
        y += joint->tangent.y * side;
        z += joint->tangent.z * side;
        SET_VERTEX(v, 0.0f, 0.0f, 0, x, y, z);
        v++;
    }

    do {
        RIBBON_LinearJoint *last, *rest;

        count = node->count;
        room = (end - v) / 2;
        if (room < count) {
            count = room;
        }
        last = joint + count;
        for (; joint != last; joint++) {
            float time, width, side0, side1, x, y, z, scroll;
            unsigned int color;

            time = Max(joint->time, 0.0f);
            scroll = joint->offset - scrollRate * time;
            joint->time = time - step;
            width = Mix(&endWidth, &startWidth, time) * joint->width;
            x = joint->position.x + group->origin.x;
            y = joint->position.y + group->origin.y;
            z = joint->position.z + group->origin.z;
            side0 = left * width;
            x0 = x + joint->tangent.x * side0;
            y0 = y + joint->tangent.y * side0;
            z0 = z + joint->tangent.z * side0;
            side1 = right * width;
            x1 = x + joint->tangent.x * side1;
            y1 = y + joint->tangent.y * side1;
            z1 = z + joint->tangent.z * side1;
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
            joint = (RIBBON_LinearJoint *)node->data + node->first;
        }
    } while (node != &group->node);
    SET_VERTEX(v, 0.0f, 0.0f, 0, x1, y1, z1);
    v++;
    return v - out;
}
