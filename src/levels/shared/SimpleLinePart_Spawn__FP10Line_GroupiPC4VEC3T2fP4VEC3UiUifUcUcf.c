/* SimpleLinePart_Spawn__FP10Line_GroupiPC4VEC3T2fP4VEC3UiUifUcUcf -- 2212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a simple line: stores its ends, its drift, its width and the colour of
 * each end, works out how fast each end fades when asked to, and emits evenly
 * spaced joints from one end to the other.
 * The retail code also normalizes the direction, which is not used afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LineData {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    float startWidth;               /* 0x18 */
    float endWidth;                 /* 0x1C */
    VEC3 drift;                     /* 0x20 */
    float startFade;                /* 0x2C: alpha lost by each end at each joint drawn */
    float endFade;                  /* 0x30 */
    float startAlpha;               /* 0x34 */
    float endAlpha;                 /* 0x38 */
    unsigned int startColor;        /* 0x3C */
    unsigned int endColor;          /* 0x40 */
    short life;                     /* 0x44 */
} LineData;

/* The axes of a line. */
typedef struct LineAxes {
    VEC3 side;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 direction;                 /* 0x18 */
} LineAxes;

typedef struct Line_Point {
    float along;                    /* 0x00 */
} Line_Point;

typedef struct LineJoint {
    float field_00;
    float along;                    /* 0x04 */
    char pad_08[0xC];
} LineJoint;

typedef struct Line_Group {
    struct Line_Group *previous;    /* 0x00 */
    struct Line_Group *next;        /* 0x04 */
    void *data;                     /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
    unsigned short system;          /* 0x10 */
    unsigned char kind;             /* 0x12 */
    LineData line;                  /* 0x14 */
} Line_Group;

typedef struct PAR_ParticleIterator {
    Line_Group *node;               /* 0x00 */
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
extern void Line_CreateGroup__FP10Line_Groupi(Line_Group *group, int type);
extern void Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(Line_Group *group, const Line_Point *point, int flag);
extern void Line_Stop__FP10Line_Group(Line_Group *group);
extern int RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(PAR_ParticleIterator *it, const Line_Group *group, int stride, int timeOffset);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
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

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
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

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Gives v unit length and returns the length it had, 0 when it is too short. */
static __inline__ float NormalizeLength(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (square < 9.5367431640625e-7f) {
        length = 0.0f;
    } else {
        float root = sqrtf(square);
        float scale = 1.0f / root;

        length = root;
        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
    return length;
}

void SimpleLinePart_Spawn__FP10Line_GroupiPC4VEC3T2fP4VEC3UiUifUcUcf(Line_Group *group, int type, const VEC3 *start, const VEC3 *end,
    float width, const VEC3 *drift, unsigned int startColor, unsigned int endColor, float life, unsigned char fadeStart, unsigned char fadeEnd,
    float density)
{
    LineData *line;
    VEC3 delta;
    float step;
    int count, i;

    Line_CreateGroup__FP10Line_Groupi(group, type);
    line = &group->line;
    Copy(&line->start, start);
    line->end.x = end->x;
    line->end.y = end->y;
    line->end.z = end->z;
    line->startWidth = width;
    line->endWidth = width;
    line->startColor = startColor;
    line->endColor = endColor;
    Copy(&line->drift, drift);
    if (fadeStart) {
        line->startAlpha = (float)(startColor >> 24);
        line->startColor = startColor & 0xFFFFFF;
        line->startFade = line->startAlpha / (life * 0.5f);
    } else {
        line->startFade = 0.0f;
    }
    if (fadeEnd) {
        line->endAlpha = (float)(endColor >> 24);
        line->endColor = endColor & 0xFFFFFF;
        line->endFade = line->endAlpha / life;
    } else {
        line->endFade = 0.0f;
    }
    Subtract(&delta, &line->end, &line->start);
    count = (int)(NormalizeLength(&delta) * density);
    step = 1.0f / (float)count;
    for (i = 0; i < count; i++) {
        Line_Point point;

        point.along = (float)i * step;
        Line_EmitJoint__FP10Line_GroupPC10Line_Pointb(group, &point, 0);
    }
}

/* Moves a line, lowers the alpha of its ends and builds the triangle strip that faces the camera;
 * stops the line when its life is over. Returns the number of vertices written.
 * As in the retail code, the ends move and lose alpha once for each joint drawn, the bits of the new
 * alpha are added to those of the last one, and the side and up axes are computed but never used. */
static int func_L01_163CA0(void *buffer, int maxVertices, Line_Group *group, const PAR_UpdateAndTesselateContext *context)
{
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

    LineVertex *vertices = buffer;
    LineVertex *out;
    LineVertex *last;
    PAR_ParticleIterator it;
    LineAxes axes;
    Line_Group *node;
    LineJoint *joint;
    LineData *line;
    float edgeX, edgeY, edgeZ;
    float u;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(LineJoint), 0))
        return 0;

    line = &group->line;
    if (--line->life <= 0) {
        Line_Stop__FP10Line_Group(group);
        return 0;
    }
    node = it.node;
    joint = it.joint;
    last = &vertices[maxVertices - 1];
    if (maxVertices < 4)
        return 0;

    Subtract(&axes.direction, &line->end, &line->start);
    Normalize(&axes.direction);
    Copy(&axes.up, &G_UpVector);
    Cross(&axes.side, &axes.up, &axes.direction);

    PUT_VERTEX(vertices, 0.0f, 0.0f, 0, line->start.x, line->start.y, line->start.z);

    out = vertices + 1;
    edgeX = 0.0f;
    edgeY = 0.0f;
    edgeZ = 0.0f;
    u = 0.0f;

    while (1) {
        int count = node->count;
        LineJoint *end;

        if ((last - out) / 2 < count)
            count = (last - out) / 2;
        end = joint + count;
        while (joint != end) {
            VEC3 position;
            float none = 0.0f;
            float x, y, z;
            float directionX, directionY, directionZ;
            float toEyeX, toEyeY, toEyeZ;
            float sideX, sideY, sideZ;
            float otherX, otherY, otherZ;
            float offsetX, offsetY, offsetZ;
            float width, square;
            unsigned int color;

            {
                float startX = line->start.x;
                float startY = line->start.y;
                float startZ = line->start.z;
                float deltaX = line->end.x - startX;
                float deltaY = line->end.y - startY;
                float deltaZ = line->end.z - startZ;

                Set(&position, deltaX * joint->along + startX, deltaY * joint->along + startY, deltaZ * joint->along + startZ);
            }
            {
                VEC3 *lineEnd = &line->end;

                Add(&line->start, &line->start, &line->drift);
                Add(lineEnd, lineEnd, &line->drift);
            }
            if (line->startFade != none) {
                line->startAlpha -= line->startFade;
                if (line->startAlpha < none)
                    line->startAlpha = 0.0f;
                line->startColor = ((unsigned int)line->startAlpha << 24) | line->startColor;
            }
            if (line->endFade != none) {
                line->endAlpha -= line->endFade;
                if (line->endAlpha < none)
                    line->endAlpha = 0.0f;
                line->endColor = ((unsigned int)line->endAlpha << 24) | line->endColor;
            }
            color = COLOR_Lerp__FUiUif(line->startColor, line->endColor, joint->along);
            x = position.x;
            y = position.y;
            z = position.z;
            width = (line->endWidth - line->startWidth) * joint->along + line->startWidth;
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
