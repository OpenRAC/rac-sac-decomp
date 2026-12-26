/* func_L03_1470A0 -- 1172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places one point of a beam along its curve, moved aside by the wave of its segment,
 * and writes the two vertices that give the beam its width there, seen from the camera.
 * The first and the last point also go to the extra vertex that joins the strips.
 * The part of the wave along the up axis is also stored on the stack and not read back.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BeamDef {
    unsigned int segmentCount; /* 0x00 */
    float width;        /* 0x04 */
    char pad_08[0x1C];
    int order;          /* 0x24 */
    unsigned int color; /* 0x28 */
    float endRange;     /* 0x2C */
    float startRange;   /* 0x30 */
    float minHold;      /* 0x34 */
    float maxHold;      /* 0x38 */
    float minRate;      /* 0x3C */
    float maxRate;      /* 0x40 */
} BeamDef;

typedef struct Beam {
    char pad_00[0x14];
    VEC3 *start; /* 0x14 */
    VEC3 *end;   /* 0x18 */
    VEC3 *up;    /* 0x1C */
    BeamDef *def;    /* 0x20 */
    char pad_24[4];
    float offset[2]; /* 0x28 */
    signed char mode; /* 0x30 */
    signed char visibleCount; /* 0x31 */
    unsigned char firstVertex; /* 0x32 */
    signed char head; /* 0x33 */
    char pad_34[2];
    signed char firstSegment; /* 0x36 */
} Beam;

typedef struct BeamSegment {
    char pad_00[8];
    float time;       /* 0x08 */
    float from[2];    /* 0x0C */
    float to[2];      /* 0x14 */
    float blend;      /* 0x1C */
    float blendRate;  /* 0x20 */
    unsigned char state; /* 0x24 */
    signed char index;   /* 0x25 */
    unsigned char nextState; /* 0x26 */
    signed char moving;  /* 0x27 */
} BeamSegment;

typedef struct BeamVertex {
    unsigned int uv;    /* 0x00 */
    unsigned int color; /* 0x04 */
    VEC3 pos;           /* 0x08 */
} BeamVertex;

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
extern MATRIX4 g_cam_worldMat;
extern BeamVertex *D_L03_003DEE88;
extern BeamVertex D_L03_003DEE60;
extern float sqrtf(float x);

static __inline__ int IsOdd(int i)
{
    return i & 1;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* The wave offset of a segment; it blends while the segment moves. */
static __inline__ float GetOffset(const BeamSegment *segment, int axis)
{
    if (segment->moving > 0)
        return Lerp(segment->from[axis], segment->to[axis], segment->blend);
    return segment->from[axis];
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void func_L03_1470A0(Beam *self, BeamSegment *segment, BeamVertex *verts, const VEC3 *control, int vertex, const VEC3 *side,
                     float t, unsigned int color, const float *offset, unsigned char closed, BeamVertex *last,
                     unsigned char first)
{
    BeamDef *def = self->def;
    VEC3 *start = self->start;
    VEC3 *end = self->end;
    VEC3 *up;
    const MATRIX4 *view = &g_cam_worldMat;
    const VEC4 *camera = &view->row[3];
    VEC3 rise;
    float centerX, centerY, centerZ;
    float shiftX, shiftY, shiftZ;
    float alongX, alongY, alongZ;
    float cameraX, cameraY, cameraZ;
    float acrossX, acrossY, acrossZ;
    float cornerX, cornerY, cornerZ;
    float bendX, bendY, bendZ;
    float s, ss, tt, scale;
    float x, y;
    unsigned int uv;

    if (offset != 0) {
        if (closed) {
            x = Lerp(GetOffset(segment, 0), offset[0], segment->time);
            y = Lerp(GetOffset(segment, 1), offset[1], segment->time);
        } else {
            x = Lerp(offset[0], GetOffset(segment, 0), segment->time);
            y = Lerp(offset[1], GetOffset(segment, 1), segment->time);
        }
    } else {
        x = GetOffset(segment, 0);
        y = GetOffset(segment, 1);
    }
    up = self->up;
    Scale(&rise, up, y);
    shiftX = side->x * x;
    shiftY = side->y * x;
    shiftZ = side->z * x;
    bendX = control->x * 2.0f;
    bendY = control->y * 2.0f;
    bendZ = control->z * 2.0f;
    tt = t * t;
    s = 1.0f - t;
    ss = s * s;
    s *= t;
    centerX = start->x * ss + bendX * s + end->x * tt + rise.x + shiftX;
    centerY = start->y * ss + bendY * s + end->y * tt + rise.y + shiftY;
    centerZ = start->z * ss + bendZ * s + end->z * tt + rise.z + shiftZ;
    alongX = end->x - start->x;
    alongY = end->y - start->y;
    alongZ = end->z - start->z;
    cameraX = centerX - camera->x;
    cameraY = centerY - camera->y;
    cameraZ = centerZ - camera->z;
    acrossX = alongY * cameraZ - alongZ * cameraY;
    acrossY = alongZ * cameraX - alongX * cameraZ;
    acrossZ = alongX * cameraY - alongY * cameraX;
    scale = def->width / sqrtf(acrossX * acrossX + acrossY * acrossY + acrossZ * acrossZ) * 0.5f;
    acrossX *= scale;
    acrossY *= scale;
    acrossZ *= scale;

    uv = IsOdd(segment->index) << 15;
    cornerX = centerX + acrossX;
    cornerY = centerY + acrossY;
    cornerZ = centerZ + acrossZ;
    do {
        BeamVertex *out = &verts[vertex];

        out->uv = uv | 0x80000000;
        out->color = color;
        out->pos.x = cornerX;
        out->pos.y = cornerY;
        out->pos.z = cornerZ;
    } while (0);
    if (last != 0 && first)
        do {
            BeamVertex *out = last;

            out->uv = uv | 0x80000000;
            out->color = color;
            out->pos.x = cornerX;
            out->pos.y = cornerY;
            out->pos.z = cornerZ;
        } while (0);
    if (&verts[vertex] == D_L03_003DEE88)
        do {
            BeamVertex *out = &D_L03_003DEE60;

            out->uv = uv;
            out->color = color;
            out->pos.x = cornerX;
            out->pos.y = cornerY;
            out->pos.z = cornerZ;
        } while (0);
    cornerX = centerX - acrossX;
    cornerY = centerY - acrossY;
    cornerZ = centerZ - acrossZ;
    do {
        BeamVertex *out = &verts[vertex + 1];

        out->uv = uv;
        out->color = color;
        out->pos.x = cornerX;
        out->pos.y = cornerY;
        out->pos.z = cornerZ;
    } while (0);
    if (last != 0 && !first)
        do {
            BeamVertex *out = last;

            out->uv = uv | 0x80000000;
            out->color = color;
            out->pos.x = cornerX;
            out->pos.y = cornerY;
            out->pos.z = cornerZ;
        } while (0);
    if (&verts[vertex + 1] == D_L03_003DEE88)
        do {
            BeamVertex *out = &D_L03_003DEE60;

            out->uv = uv;
            out->color = color;
            out->pos.x = cornerX;
            out->pos.y = cornerY;
            out->pos.z = cornerZ;
        } while (0);
}
