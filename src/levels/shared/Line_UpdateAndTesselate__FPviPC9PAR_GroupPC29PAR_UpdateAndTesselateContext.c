/* Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of a line particle: a ribbon between two moving points that
 * faces the camera and scrolls its texture. Returns the number of vertices written.
 * As in the retail code, the horizontal axis across the line is worked out but not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LineData {
    const VEC3 *start;              /* 0x00 */
    const VEC3 *end;                /* 0x04 */
    float width;                    /* 0x08 */
    float scroll;                   /* 0x0C */
    float textureStep;              /* 0x10 */
    float scrollSpeed;              /* 0x14 */
    unsigned int color;             /* 0x18 */
} LineData;

/* The axes of a line. */
typedef struct LineAxes {
    VEC3 side;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 direction;                 /* 0x18 */
} LineAxes;

typedef struct LineJoint {
    float field_00;
    float along;                    /* 0x04 */
    char pad_08[0xC];
} LineJoint;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    void *data;                     /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
    unsigned short system;          /* 0x10 */
    unsigned char kind;             /* 0x12 */
    LineData line;                  /* 0x14 */
    char pad_30[0x2C];
    unsigned char hidden;           /* 0x5C */
} PAR_Group;

typedef struct PAR_ParticleIterator {
    PAR_Group *node;                /* 0x00 */
    LineJoint *joint;               /* 0x04 */
} PAR_ParticleIterator;

typedef struct DRAW_RenderContext {
    char pad_00[0x70];
    VEC3 eye;                       /* 0x70 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render; /* 0x00 */
} PAR_UpdateAndTesselateContext;

typedef struct LineVertex {
    float u, v;                     /* 0x00 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} LineVertex;

extern const VEC3 G_UpVector;

extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it, const PAR_Group *group, int stride, int timeOffset);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

/* Gives v unit length, unless it is too short for that. */
static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

/* Writes one vertex of the strip. */
#define PUT_VERTEX(vertex, s, t, rgba, px, py, pz) \
    do { \
        LineVertex *vertex_ = (vertex); \
\
        vertex_->u = (s); \
        vertex_->v = (t); \
        vertex_->color = (rgba); \
        vertex_->pos.x = (px); \
        vertex_->pos.y = (py); \
        vertex_->pos.z = (pz); \
    } while (0)

int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *buffer, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    LineVertex *vertices = buffer;
    LineVertex *out;
    LineVertex *last;
    PAR_ParticleIterator it;
    LineAxes axes;
    PAR_Group *node;
    LineJoint *joint;
    LineData *line;
    unsigned int color;
    float edgeX, edgeY, edgeZ;
    float u;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(LineJoint), 0))
        return 0;

    line = &group->line;
    if (group->hidden)
        return 0;

    node = it.node;
    joint = it.joint;
    last = &vertices[maxVertices - 1];
    if (maxVertices < 4)
        return 0;

    color = line->color;
    Subtract(&axes.direction, line->end, line->start);
    Normalize(&axes.direction);
    Copy(&axes.up, &G_UpVector);
    Cross(&axes.side, &axes.up, &axes.direction);

    PUT_VERTEX(vertices, 0.0f, 0.0f, 0, line->start->x, line->start->y, line->start->z);

    out = vertices + 1;
    edgeX = 0.0f;
    edgeY = 0.0f;
    edgeZ = 0.0f;
    line->scroll -= line->scrollSpeed;
    if (line->scroll < 1.0f)
        line->scroll += 1.0f;
    u = line->scroll;

    while (1) {
        int count = node->count;
        LineJoint *end;

        if ((last - out) / 2 < count)
            count = (last - out) / 2;
        end = joint + count;
        while (joint != end) {
            VEC3 position;
            float x, y, z;
            float directionX, directionY, directionZ;
            float toEyeX, toEyeY, toEyeZ;
            float sideX, sideY, sideZ;
            float otherX, otherY, otherZ;
            float offsetX, offsetY, offsetZ;
            float width, square;

            Lerp(&position, line->start, line->end, joint->along);
            x = position.x;
            y = position.y;
            z = position.z;
            width = line->width;
            toEyeX = x - context->render->eye.x;
            toEyeY = y - context->render->eye.y;
            toEyeZ = z - context->render->eye.z;
            directionX = axes.direction.x;
            directionY = axes.direction.y;
            directionZ = axes.direction.z;
            sideX = toEyeY * directionZ - toEyeZ * directionY;
            sideY = toEyeZ * directionX - toEyeX * directionZ;
            sideZ = toEyeX * directionY - toEyeY * directionX;
            square = sideX * sideX + sideY * sideY + sideZ * sideZ;
            if (square > 1.00000011e-06f)
                width = width / sqrtf(square);
            offsetX = sideX * width;
            offsetY = sideY * width;
            offsetZ = sideZ * width;
            otherX = x + offsetX;
            otherY = y + offsetY;
            otherZ = z + offsetZ;
            edgeX = x - offsetX;
            edgeY = y - offsetY;
            edgeZ = z - offsetZ;

            PUT_VERTEX(&out[0], u, 0.0f, color, otherX, otherY, otherZ);
            PUT_VERTEX(&out[1], u, 1.0f, color, edgeX, edgeY, edgeZ);
            out += 2;

            u += line->textureStep;
            joint++;
        }
        node = node->next;
        if (node == group)
            break;
        joint = (LineJoint *)node->data + node->first;
    }

    PUT_VERTEX(out, 0.0f, 0.0f, 0, edgeX, edgeY, edgeZ);
    out++;
    return out - vertices;
}
