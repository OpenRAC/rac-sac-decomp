/* Cylinder_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1 -- 2776 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the side of a cylinder along a bent axis towards a target point. The axis is a quarter
 * of an ellipse whose center lies beside the start, across the given direction; it begins on the
 * far side of that center, in the given direction, and only the first ring of points lies at the
 * start itself. One triangle strip is built for each segment, between the previous ring of points
 * and the next one, with the radius blended from the start value to the end value; the scrolled
 * texture offsets of the two rings are put in increasing order after they wrap. After the drawing
 * the turn angle and the texture scroll of the configuration advance and wrap. Nothing is drawn
 * with fewer than 3 or more than 32 sides, or without segments.
 *
 * As in the retail code, the way from the start to the target is also kept on the stack and never
 * read, the first point of the axis is worked out and never used, each point of a ring is stored
 * with its cosine part alone before the whole sum overwrites it, and the texture offset round the
 * cylinder is worked out twice for each pair of points.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CylinderBendy_Config {
    float startRadius;              /* 0x00 */
    float endRadius;                /* 0x04 */
    char pad_08[4];
    unsigned int segments;          /* 0x0C: rings along the bend */
    float spinSpeed;                /* 0x10 */
    float spin;                     /* 0x14: angle of the first side */
    int scrollSpeed;                /* 0x18 */
    int scroll;                     /* 0x1C: texture offset along the bend */
    unsigned int sides;             /* 0x20 */
    char pad_24[0x10];
    unsigned int color;             /* 0x34 */
} CylinderBendy_Config;

struct ExtMaterial;

typedef struct CylinderVertex {
    unsigned int uv;                /* 0x00: u in the low half, v in the high half */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CylinderVertex;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern char *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const struct ExtMaterial *ext);
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);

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

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Leaves the output alone when the squared length is below the minimum. */
static __inline__ void NormalizeAbove(VEC3 *out, const VEC3 *v, float minimum)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < minimum)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    NormalizeAbove(out, v, 9.5367432e-07f);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Brings a value that left a cyclic range back in at the other end; returns the new value. */
static __inline__ float WrapFloat(float *value, float low, float high)
{
    float x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = x - high + low;
    return x;
}

static __inline__ int WrapInt(int *value, int low, int high)
{
    int x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = x - high + low;
    return x;
}

void Cylinder_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1(unsigned int material, const VEC3 *start, const VEC3 *target, const VEC3 *dir, CylinderBendy_Config *config, const VEC3 *reference)
{
    CylinderVertex *vertices;
    VEC3 ring[32 + 1];               /* the points of the previous ring */
    float cosines[32 + 1];
    float sines[32 + 1];
    VEC3 side;
    VEC3 up;
    VEC3 delta;
    VEC3 center;
    VEC3 centers[32 + 1];         /* the points of the bent axis */
    VEC3 previous;
    VEC3 current;
    VEC3 forward;
    VEC3 left;
    VEC3 normal;
    VEC3 point;
    float uStep, vStep, angleStep, angle, bendStep;
    float sideLength, forwardLength;
    int count;
    unsigned int segment, corner, column, row;

#define PUT_VERTEX(VERTEX, UV, COLOR, POINT) \
    do { \
        CylinderVertex *out = (VERTEX); \
        out->uv = (UV); \
        out->color = (COLOR); \
        out->pos.x = (POINT).x; \
        out->pos.y = (POINT).y; \
        out->pos.z = (POINT).z; \
    } while (0)

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    if (config->sides < 3 || config->sides > 32)
        return;
    if (config->segments == 0)
        return;
    count = config->sides * 2 + 2;
    vertices = (CylinderVertex *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count * config->segments, material, 0);
    if (vertices == 0)
        return;
    uStep = 1.0f / (float)config->sides;
    vStep = 1.0f / (float)config->segments;
    angleStep = uStep * (2.0f * 3.1415927f);
    angle = config->spin;
    Cross(&side, reference, dir);
    Normalize(&side, &side);
    Cross(&up, dir, &side);
    Subtract(&delta, target, start);
    sideLength = Dot(&delta, &side);
    forwardLength = Dot(&delta, dir);
    AddScaled(&center, start, &side, sideLength);
    bendStep = vStep * (0.5f * 3.1415927f);
    for (segment = 0; segment <= config->segments; segment++) {
        AddScaled(&centers[segment], &center, &side, cosf(bendStep * (float)segment) * sideLength);
        AddScaled(&centers[segment], &centers[segment], dir, sinf(bendStep * (float)segment) * forwardLength);
    }
    Copy(&previous, start);
    for (corner = 0; corner <= config->sides; corner++) {
        cosines[corner] = cosf(angle);
        sines[corner] = sinf(angle);
        AddScaled(&ring[corner], &previous, &side, cosines[corner] * config->startRadius);
        AddScaled(&ring[corner], &ring[corner], &up, sines[corner] * config->startRadius);
        angle += angleStep;
    }
    for (row = 1; row <= config->segments; row++) {
        float progress = (float)row * vStep;
        float radius = (config->endRadius - config->startRadius) * progress + config->startRadius;

        Copy(&current, &centers[row]);
        Subtract(&forward, &current, &previous);
        Normalize(&forward, &forward);
        Cross(&left, &up, &forward);
        Normalize(&left, &left);
        Cross(&normal, &forward, &left);
        for (column = 0; column <= config->sides; column++) {
            unsigned int v0, v1, first, uv0, uv1;

            AddScaled(&point, &current, &left, cosines[column] * radius);
            AddScaled(&point, &point, &normal, sines[column] * radius);
            v0 = (unsigned int)((float)config->scroll + (float)(row - 1) * vStep * 32768.0f) & 0xFFFF;
            first = v0;
            v1 = (unsigned int)((float)config->scroll + progress * 32768.0f) & 0xFFFF;
            if (v1 < v0) {
                v0 = v1;
                v1 = first;
            }
            uv0 = (unsigned int)((float)(column * 0x8000) * uStep) | (v0 << 16);
            uv1 = (unsigned int)((float)(column * 0x8000) * uStep) | (v1 << 16);
            PUT_VERTEX(&vertices[column * 2], uv0, config->color, ring[column]);
            PUT_VERTEX(&vertices[column * 2 + 1], uv1, config->color, point);
            Copy(&ring[column], &point);
        }
        vertices += count;
        Copy(&previous, &current);
    }
    config->spin += config->spinSpeed;
    WrapFloat(&config->spin, -3.1415927f, 3.1415927f);
    config->scroll += config->scrollSpeed;
    WrapInt(&config->scroll, 0, 0xF000);
}
