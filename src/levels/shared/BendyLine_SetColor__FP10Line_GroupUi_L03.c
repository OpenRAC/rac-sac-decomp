/* BendyLine_SetColor__FP10Line_GroupUi -- 1544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the color of a bendy line. The second function builds the triangle strip
 * of a line: a ribbon that follows its points, turned towards the camera, with
 * a scrolling texture and optionally transparent ends.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[3][4];                       /* 0x40 */
    VEC3 eye;                               /* 0x70 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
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

/* The look of a line. */
typedef struct Line_Config {
    float startWidth;                       /* 0x00 */
    float endWidth;                         /* 0x04 */
    float textureStep;                      /* 0x08 */
    float scrollSpeed;                      /* 0x0C */
    unsigned char fadeEnds;                 /* 0x10 */
} Line_Config;

typedef struct Line_Settings {
    const VEC3 *points;                     /* 0x00 */
    int count;                              /* 0x04 */
    const Line_Config *config;              /* 0x08 */
    float scroll;                           /* 0x0C */
    unsigned int color;                     /* 0x10 */
} Line_Settings;

typedef struct Line_Group {
    PAR_Group group;                        /* 0x00 */
    Line_Settings line;                     /* 0x14 */
} Line_Group;

typedef struct Line_Joint {
    float life;                             /* 0x00 */
    float along;                            /* 0x04: 0 at the start width, 1 at the end width */
    char pad_08[0xC];
} Line_Joint;

/* A position in the blocks of a group. */
typedef struct PAR_ParticleIterator {
    PAR_Group *block;                       /* 0x00 */
    Line_Joint *particle;                   /* 0x04 */
} PAR_ParticleIterator;

typedef struct Line_Vertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} Line_Vertex;

extern const VEC3 G_AtVector;
extern float sqrtf(float x);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *start, const PAR_Group *group, int stride, int lifeOffset);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

/* Writes one vertex of the strip. */
#define PUT_VERTEX(vertex, uValue, vValue, colorValue, xValue, yValue, zValue) \
    do { \
        (vertex)->u = (uValue); \
        (vertex)->v = (vValue); \
        (vertex)->color = (colorValue); \
        (vertex)->pos.x = (xValue); \
        (vertex)->pos.y = (yValue); \
        (vertex)->pos.z = (zValue); \
    } while (0)

void BendyLine_SetColor__FP10Line_GroupUi(Line_Group *self, unsigned int color)
{
    self->line.color = color;
}

static int func_L03_161D00(Line_Vertex *vertices, int vertexCount, Line_Group *self, const PAR_UpdateAndTesselateContext *context)
{
    PAR_ParticleIterator start;
    VEC3 lastDirection;
    VEC3 pos;
    VEC3 tangent;
    VEC3 direction;
    VEC3 nextPos;
    Line_Settings *line;
    const Line_Config *config;
    const VEC3 *points;
    PAR_Group *block;
    Line_Joint *joint;
    Line_Vertex *vertex;
    int count;
    Line_Vertex *lastVertex;
    unsigned int color, endColor;
    float x, y, z;                          /* the second edge of the last pair */
    float scroll, u;
    int index;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&start, &self->group, sizeof(Line_Joint), 0))
        return 0;
    points = self->line.points;
    block = start.block;
    joint = start.particle;
    line = &self->line;
    count = line->count;
    config = line->config;
    lastVertex = &vertices[vertexCount - 1];
    if (vertexCount < 4)
        return 0;
    vertex = vertices;
    PUT_VERTEX(vertex, 0.0f, 0.0f, 0, points[0].x, points[0].y, points[0].z);
    vertex++;
    x = 0.0f;
    scroll = line->scroll + config->scrollSpeed;
    y = 0.0f;
    z = 0.0f;
    line->scroll = scroll;
    if (scroll > 1.0f)
        line->scroll = scroll - 1.0f;
    u = line->scroll;
    color = line->color;
    endColor = color & 0xFFFFFF;
    Copy(&lastDirection, &G_AtVector);
    Copy(&pos, &points[0]);
    index = 0;
    for (;;) {
        int room = (lastVertex - vertex) / 2;
        int joints = block->count;
        Line_Joint *end;

        if (room < joints)
            joints = room;
        end = joint + joints;
        while (joint != end) {
            Line_Joint *next = joint + 1;
            float posX, posY, posZ, offsetX, offsetY, offsetZ, leftX, leftY, leftZ;
            float sideX, sideY, sideZ, lengthSquared, width;
            unsigned int jointColor;

            index++;
            if (next != end) {
                Copy(&nextPos, &points[index]);
                Sub(&direction, &nextPos, &pos);
                NormalizeOr(&direction, &direction, &lastDirection);
                /* The index starts at 1 here, so the average is always taken. */
                if (index == 0) {
                    Copy(&tangent, &direction);
                } else {
                    Add(&tangent, &direction, &lastDirection);
                    NormalizeOr(&tangent, &tangent, &lastDirection);
                }
            } else {
                Copy(&tangent, &lastDirection);
            }
            posX = pos.x;
            posY = pos.y;
            posZ = pos.z;
            {
                const DRAW_RenderContext *render = context->render;
                float dx = posX - render->eye.x;
                float dy = posY - render->eye.y;
                float dz = posZ - render->eye.z;
                float tx = tangent.x;
                float ty = tangent.y;
                float tz = tangent.z;

                sideX = dy * tz - dz * ty;
                sideY = dz * tx - dx * tz;
                sideZ = dx * ty - dy * tx;
            }
            lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
            jointColor = color;
            if (config->fadeEnds && (index == 1 || index == count))
                jointColor = endColor;
            width = (config->endWidth - config->startWidth) * joint->along + config->startWidth;
            if (lengthSquared > 1.0000001e-06f)
                width /= sqrtf(lengthSquared);
            offsetX = sideX * width;
            offsetY = sideY * width;
            offsetZ = sideZ * width;
            leftX = posX + offsetX;
            leftY = posY + offsetY;
            leftZ = posZ + offsetZ;
            x = posX - offsetX;
            y = posY - offsetY;
            z = posZ - offsetZ;
            {
                Line_Vertex *second = vertex + 1;

                PUT_VERTEX(vertex, u, 0.0f, jointColor, leftX, leftY, leftZ);
                PUT_VERTEX(second, u, 1.0f, jointColor, x, y, z);
                vertex += 2;
            }
            u += config->textureStep;
            joint = next;
            Copy(&pos, &nextPos);
            Copy(&lastDirection, &direction);
        }
        block = block->next;
        if (block != &self->group)
            joint = (Line_Joint *)block->data + block->first;
        else
            break;
    }
    PUT_VERTEX(vertex, 0.0f, 0.0f, 0, x, y, z);
    vertex++;
    return vertex - vertices;
}
