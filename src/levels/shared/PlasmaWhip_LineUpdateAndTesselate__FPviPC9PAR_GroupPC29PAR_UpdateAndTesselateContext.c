/* PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the triangle strip of the plasma whip: a ribbon through the nodes of the whip that faces
 * the camera, bends smoothly from node to node, scrolls its texture and fades at its end. Returns
 * the number of vertices written.
 *
 * Note: the check of the active player in front of the test for room is read by nobody and leaves no
 * instruction. Its traces are the comparison with the least number of vertices, which stands behind
 * the end of the block before it, and an argument register that nothing visible uses, so that the
 * line's data has the next one. That the check begins with a global variable is visible from this
 * register; which one it is is not.
 *
 * At the last joint of each block the retail code also copies the place and the direction of a next
 * joint, although it has not set them there: they are what an earlier joint left, or unset when
 * there was none.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WhipNodeData {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
} WhipNodeData;

typedef struct WhipState {
    char pad_00[0x68];
    VEC3 handle;                    /* 0x68 */
    WhipNodeData nodes[18];         /* 0x74 */
} WhipState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    WhipState *state;               /* 0x58 */
} Moby;

typedef struct LineData {
    Moby *owner;                    /* 0x00 */
    float scroll;                   /* 0x04 */
} LineData;

typedef struct LineConfig {
    float startWidth;               /* 0x00 */
    float endWidth;                 /* 0x04 */
    float textureStep;              /* 0x08 */
    float scrollSpeed;              /* 0x0C */
} LineConfig;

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

/* Only the member read here. */
typedef struct PLAYER {
    char pad_000[0x274];
    float health;                   /* 0x274 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern LineConfig D_L03_002D79E0;
extern unsigned int PlasmaWhipShared_GetLineColor__Fv(void);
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

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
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

/* Sets out to v with unit length, or to the other vector when v is too short for that. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *other)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-7f) {
        Copy(out, other);
    } else {
        float length = sqrtf(square);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

/* Gives the width of the line at a part of its length. */
static __inline__ float GetWidth(const LineConfig *config, float along)
{
    return (config->endWidth - config->startWidth) * along + config->startWidth;
}

/* Finds the direction to the next joint, and the direction across which the line is spread at this one:
 * half way between the directions before and behind it. */
static __inline__ void GetTangent(VEC3 *tangent, const LineJoint *next, const LineJoint *end, VEC3 *nextPosition,
    VEC3 *nextDirection, const WhipState *state, const VEC3 *position, const VEC3 *direction, int index)
{
    if (next != end) {
        Copy(nextPosition, &state->nodes[index].pos);
        Subtract(nextDirection, nextPosition, position);
        NormalizeOr(nextDirection, nextDirection, direction);
        if (index != 0) {
            Add(tangent, nextDirection, direction);
            NormalizeOr(tangent, tangent, direction);
            return;
        }
    }
    Copy(tangent, direction);
}

int PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *buffer, int maxVertices, PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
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
    PAR_ParticleIterator it;
    VEC3 position;
    VEC3 direction;
    PAR_Group *node;
    LineJoint *joint;
    LineData *line;
    WhipState *state;
    unsigned int color;
    unsigned int endColor;
    LineVertex *last;
    int index;
    int alive;
    const LineConfig *config = &D_L03_002D79E0;
    float edgeX, edgeY, edgeZ;
    float u;

    if (!RIBBON_ClearInactiveJoints__FP20PAR_ParticleIteratorPC9PAR_Groupii(&it, group, sizeof(LineJoint), 0))
        return 0;

    color = PlasmaWhipShared_GetLineColor__Fv();
    endColor = color & 0xFFFFFF;
    line = &group->line;
    state = line->owner->state;
    node = it.node;
    joint = it.joint;
    last = &vertices[maxVertices - 1];
    alive = g_pActivePlayer != 0 && g_pActivePlayer->health > 0.0f;
    if (maxVertices < 4)
        return 0;

    PUT_VERTEX(vertices, 0.0f, 0.0f, 0, state->handle.x, state->handle.y, state->handle.z);
    out = vertices + 1;
    edgeX = 0.0f;
    line->scroll += config->scrollSpeed;
    edgeY = 0.0f;
    edgeZ = 0.0f;
    if (line->scroll > 1.0f)
        line->scroll -= 1.0f;
    u = line->scroll;
    index = 0;
    Copy(&position, &state->handle);
    Subtract(&direction, &state->handle, &line->owner->pos);
    Normalize(&direction);

    while (1) {
        int count = node->count;
        LineJoint *end;

        if ((last - out) / 2 < count)
            count = (last - out) / 2;
        end = joint + count;
        while (joint != end) {
            VEC3 tangent;
            VEC3 nextDirection;
            VEC3 nextPosition;
            LineJoint *next = joint + 1;
            unsigned int rgba;
            float x, y, z;
            float directionX, directionY, directionZ;
            float toEyeX, toEyeY, toEyeZ;
            float sideX, sideY, sideZ;
            float otherX, otherY, otherZ;
            float offsetX, offsetY, offsetZ;
            float width, square;

            GetTangent(&tangent, next, end, &nextPosition, &nextDirection, state, &position, &direction, index);
            x = position.x;
            y = position.y;
            z = position.z;
            width = GetWidth(config, joint->along);
            toEyeX = x - context->render->eye.x;
            toEyeY = y - context->render->eye.y;
            toEyeZ = z - context->render->eye.z;
            directionX = tangent.x;
            directionY = tangent.y;
            directionZ = tangent.z;
            sideX = toEyeY * directionZ - toEyeZ * directionY;
            sideY = toEyeZ * directionX - toEyeX * directionZ;
            sideZ = toEyeX * directionY - toEyeY * directionX;
            rgba = index == 18 ? endColor : color;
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

            PUT_VERTEX(&out[0], u, 0.0f, rgba, otherX, otherY, otherZ);
            PUT_VERTEX(&out[1], u, 1.0f, rgba, edgeX, edgeY, edgeZ);
            out += 2;

            u += config->textureStep;
            Copy(&position, &nextPosition);
            Copy(&direction, &nextDirection);
            index++;
            joint = next;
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
