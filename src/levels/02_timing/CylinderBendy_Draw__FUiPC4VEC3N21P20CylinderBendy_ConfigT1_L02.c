/* CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1 -- 3432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the side of a cylinder that is pulled out of its straight direction. The pull is
 * a vector whose length, multiplied by the stiffness and reduced by the rest length,
 * gives the bend, up to a maximum; a pull that is too short does not bend anything. Ring
 * after ring the axis turns further towards the opposite side of the pull, by one step of
 * the bend for each ring. The whole side is one triangle strip that takes the pairs of
 * rings one after the other. The radius is blended from the start value towards the end
 * value; the steps are counted for one segment more than there are, so the last ring
 * stops one step before the end radius and the full length. The texture is a disc: the
 * offset from its centre grows with the square of the progress along the cylinder. From
 * the first fading ring on, the alpha of the colour runs out towards the last ring. After
 * the drawing the turn angle and the texture scroll of the configuration advance and
 * wrap, and the centre of the last ring is stored in it. Nothing is drawn with fewer than
 * 3 or more than 32 sides, or without rings. As in the retail code, every point of a ring
 * is written twice: first with its part along one of the two directions across the axis,
 * then with both parts. The first store is never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CylinderBendy_Config {
    float startRadius;              /* 0x00 */
    float endRadius;                /* 0x04 */
    float length;                   /* 0x08 */
    unsigned int segments;          /* 0x0C: rings along the cylinder */
    float spinSpeed;                /* 0x10 */
    float spin;                     /* 0x14: angle of the first side */
    int scrollSpeed;                /* 0x18 */
    int scroll;                     /* 0x1C */
    unsigned int sides;             /* 0x20 */
    float stiffness;                /* 0x24 */
    float maxBend;                  /* 0x28 */
    float restLength;               /* 0x2C */
    unsigned int fadeStart;         /* 0x30: first ring that fades */
    unsigned int color;             /* 0x34 */
    VEC3 end;                       /* 0x38: centre of the last ring */
} CylinderBendy_Config;

struct ExtMaterial;

typedef struct CylinderVertex {
    unsigned int uv;                /* 0x00: u in the low half, v in the high half */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CylinderVertex;

typedef struct Bool {
    unsigned char value;
} Bool;

extern const VEC3 g_zeroVec3;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern char *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const struct ExtMaterial *ext);
extern float sqrtf(float x);
extern float cosf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Leaves the output alone when the vector is too short. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367432e-07f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

/* The same, and returns the length the vector had, or zero when it is too short. */
static __inline__ float NormalizeLength(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (lengthSquared < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    out->x = v->x * inverse;
    out->y = v->y * inverse;
    out->z = v->z * inverse;
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ Bool IsNearZero(float x)
{
    Bool result;

    result.value = __builtin_fabsf(x) <= 0.00001f;
    return result;
}

/* The sine and the cosine of an angle of -pi .. pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* Brings a value that left a cyclic range back in at the other end; returns the new value. */
static __inline__ float WrapFloat(float *value, float low, float high)
{
    float x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = low + (x - high);
    return x;
}

static __inline__ int WrapInt(int *value, int low, int high)
{
    int x = *value;

    if (x < low) {
        x = high - (low - x);
        *value = x;
    } else if (x > high) {
        x = low + (x - high);
        *value = x;
    }
    return x;
}

/* Turns an offset from the centre of the texture, -0.5 .. 0.5, into a packed coordinate. */
static __inline__ unsigned int PackTexel(float x)
{
    return (unsigned int)((x + 0.5f) * 30583.0f);
}

void CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1(unsigned int material, const VEC3 *start, const VEC3 *pull, const VEC3 *dir, CylinderBendy_Config *config, const VEC3 *reference)
{
    VEC3 ring[32 + 1];              /* the points of the previous ring */
    float cosines[32 + 1];
    float sines[32 + 1];
    VEC3 side, up, bend, pullDir, current;
    unsigned int count;
    CylinderVertex *vertices;
    float lowest, highest;
    float uStep, vStep, angleStep, segmentLength, angle, pullLength, amount, fadeStep;
    unsigned int corner, row, column;

#define PUT_VERTEX(VERTEX, UV, COLOR, POINT) \
    do { \
        CylinderVertex *out = (VERTEX); \
        out->uv = (UV); \
        out->color = (COLOR); \
        out->pos.x = (POINT).x; \
        out->pos.y = (POINT).y; \
        out->pos.z = (POINT).z; \
    } while (0)

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6), 0);
    if (config->sides < 3 || config->sides > 32)
        return;
    if (config->segments == 0)
        return;
    count = config->sides * 2 + 2;
    vertices = (CylinderVertex *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count * config->segments, material, 0);
    if (vertices == 0)
        return;
    uStep = 1.0f / (float)(config->sides + 1);
    vStep = 1.0f / (float)(config->segments + 1);
    angleStep = uStep * (2.0f * 3.1415927f);
    segmentLength = config->length * vStep;
    angle = config->spin;
    Cross(&side, reference, dir);
    Normalize(&side, &side);
    Cross(&up, dir, &side);
    Copy(&bend, &g_zeroVec3);
    Copy(&pullDir, pull);
    pullLength = NormalizeLength(&pullDir, &pullDir);
    amount = pullLength * config->stiffness - config->restLength;
    if (!IsNearZero(pullLength).value && amount > 0.0f) {
        if (config->maxBend < amount)
            amount = config->maxBend;
        AddScaledTo(&bend, &pullDir, -amount * vStep);
    }
    lowest = -3.1415927f;
    highest = 3.1415927f;
    Copy(&current, start);
    for (corner = 0; corner <= config->sides; corner++) {
        if (angle < lowest)
            angle = highest - (lowest - angle);
        else if (angle > highest)
            angle = lowest + (angle - highest);
        SinCos(angle, &sines[corner], &cosines[corner]);
        angle += angleStep;
        AddScaled(&ring[corner], &current, &side, cosines[corner] * config->startRadius);
        AddScaledTo(&ring[corner], &up, sines[corner] * config->startRadius);
    }
    fadeStep = 1.0f / ((float)(config->segments - config->fadeStart) + 1.0f);
    for (row = 1; row <= config->segments; row++) {
        float farOffset = (float)row * vStep;
        float nearOffset = (float)(row - 1) * vStep;
        float radius = (config->endRadius - config->startRadius) * farOffset + config->startRadius;
        VEC3 forward, left, normal, next;

        AddScaled(&forward, dir, &bend, (float)row);
        Normalize(&forward, &forward);
        Cross(&left, &up, &forward);
        Normalize(&left, &left);
        Cross(&normal, &forward, &left);
        AddScaled(&next, &current, &forward, segmentLength);
        farOffset *= farOffset;
        nearOffset *= nearOffset;
        for (column = 0; column <= config->sides; column++) {
            VEC3 point;
            unsigned int opposite = config->sides - column;

            AddScaled(&point, &next, &left, cosines[column] * radius);
            AddScaledTo(&point, &normal, sines[column] * radius);
            {
                unsigned int nearUV, farUV, nearColor, farColor;
                float sine, cosine;
                unsigned int u, alpha;

                sine = sines[opposite];
                u = PackTexel(nearOffset * 0.5f * sine);
                cosine = cosines[opposite];
                nearUV = u | (PackTexel(nearOffset * 0.5f * cosine) << 16);
                u = PackTexel(farOffset * 0.5f * sine);
                farUV = u | (PackTexel(farOffset * 0.5f * cosine) << 16);
                nearColor = farColor = config->color;
                alpha = config->color >> 24;
                if (row >= config->fadeStart) {
                    unsigned int nearAlpha = (unsigned int)((float)(config->segments - row + 1) * fadeStep * (float)alpha);
                    unsigned int farAlpha = (unsigned int)((float)(config->segments - row) * fadeStep * (float)alpha);

                    nearColor = (config->color & 0xFFFFFF) | (nearAlpha << 24);
                    farColor = (config->color & 0xFFFFFF) | (farAlpha << 24);
                }
                PUT_VERTEX(&vertices[column * 2], nearUV, nearColor, ring[column]);
                PUT_VERTEX(&vertices[column * 2 + 1], farUV, farColor, point);
            }
            Copy(&ring[column], &point);
        }
        vertices += count;
        Copy(&current, &next);
    }
    config->spin += config->spinSpeed;
    WrapFloat(&config->spin, -3.1415927f, 3.1415927f);
    config->scroll += config->scrollSpeed;
    WrapInt(&config->scroll, 0, 0xF0000);
    Copy(&config->end, &current);
}
