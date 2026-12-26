/* Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1 -- 1376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the side of a straight cylinder, or of a cone when the two radii differ,
 * as one triangle strip between a point and the point a given length further along
 * the axis direction. The two directions across the axis come from the reference
 * direction; when that is parallel to the axis, the world forward axis is used.
 * Each side adds one vertex at both ends with the scrolled texture offset. After the
 * drawing the turn angle and the texture scroll of the configuration advance and wrap.
 * With fewer than three sides nothing is drawn.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Cylinder_Config {
    float startRadius;              /* 0x00 */
    float endRadius;                /* 0x04 */
    float length;                   /* 0x08 */
    unsigned int sides;             /* 0x0C */
    float spinSpeed;                /* 0x10 */
    float spin;                     /* 0x14: angle of the first side */
    int scrollSpeed;                /* 0x18 */
    int scroll;                     /* 0x1C: texture offset along the axis */
    unsigned int startColor;        /* 0x20 */
    unsigned int endColor;          /* 0x24 */
} Cylinder_Config;

struct ExtMaterial;

typedef struct CylinderVertex {
    unsigned int uv;                /* 0x00: u in the low half, v in the high half */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CylinderVertex;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern char *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const struct ExtMaterial *ext);
extern const VEC3 G_AtVector;
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ int IsNearZero(float x)
{
    return __builtin_fabsf(x) <= 0.00001f;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Leaves the output alone when the vector is too short. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 9.5367432e-07f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* A point plus two scaled directions. */
static __inline__ void AddScaled2(VEC3 *out, const VEC3 *a, const VEC3 *b, float s, const VEC3 *c, float t)
{
    out->x = a->x + b->x * s + c->x * t;
    out->y = a->y + b->y * s + c->y * t;
    out->z = a->z + b->z * s + c->z * t;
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

void Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(unsigned int material, const VEC3 *pos, const VEC3 *dir, Cylinder_Config *config, const VEC3 *reference)
{
    CylinderVertex *vertices;
    VEC3 side;
    VEC3 up;
    VEC3 end;
    VEC3 startPoint;
    VEC3 endPoint;
    float uStep, angleStep, angle;
    unsigned int i;
    int count;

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
    if (config->sides < 3)
        return;
    count = config->sides * 2 + 2;
    uStep = 1.0f / (float)config->sides;
    angleStep = uStep * (2.0f * 3.1415927f);
    vertices = (CylinderVertex *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count, material, 0);
    if (vertices == 0)
        return;
    Cross(&side, reference, dir);
    if ((unsigned char)IsNearZero(LengthSquared(&side)))
        Cross(&side, &G_AtVector, dir);
    Normalize(&side, &side);
    Cross(&up, dir, &side);
    AddScaled(&end, pos, dir, config->length);
    angle = config->spin;
    for (i = 0; i <= config->sides; i++) {
        float cosine = cosf(angle);
        float sine = sinf(angle);
        unsigned int startUV, endUV;

        AddScaled2(&startPoint, pos, &side, cosine * config->startRadius, &up, sine * config->startRadius);
        AddScaled2(&endPoint, &end, &side, cosine * config->endRadius, &up, sine * config->endRadius);
        startUV = (unsigned int)((float)(i * 0x8000) * uStep) | (config->scroll << 16);
        endUV = (unsigned int)((float)(i * 0x8000) * uStep) | ((config->scroll + 0x8000) << 16);
        PUT_VERTEX(&vertices[i * 2], startUV, config->startColor, startPoint);
        PUT_VERTEX(&vertices[i * 2 + 1], endUV, config->endColor, endPoint);
        angle += angleStep;
    }
    config->spin += config->spinSpeed;
    WrapFloat(&config->spin, -3.1415927f, 3.1415927f);
    config->scroll += config->scrollSpeed;
    WrapInt(&config->scroll, 0, 0x8000);
}
