/* GCSLASER_DrawTrail__FPC17GCSLASER_InstancePC4VEC3fPC15GCSLASER_ConfigfPC7MATRIX3 -- 1816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the Giant Clank laser as a strip that faces the camera and follows the given direction,
 * while its centre line sways with the sum of three rotating waves. The strip is clipped to the
 * view, faded from its start and written straight into the vertex buffer. A trail of sparks
 * follows it, whose last actor is returned.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/15_giant_clank_metalis/LEVEL_15_11DEA8.c.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct DRAW_VertexUVColorPos {
    float s;                        /* 0x00 */
    float t;                        /* 0x04 */
    unsigned int color;             /* 0x08 */
    float x;                        /* 0x0C */
    float y;                        /* 0x10 */
    float z;                        /* 0x14 */
} DRAW_VertexUVColorPos;

typedef struct GCS_FIRECRACKER_SortedTrailActor GCS_FIRECRACKER_SortedTrailActor;

typedef struct GCSLASER_Instance {
    char pad_00[8];
    VEC2 waves[3];                  /* 0x08 */
    VEC2 startWaves[3];             /* 0x20 */
    VEC2 turns[3];                  /* 0x38 */
    GCS_FIRECRACKER_SortedTrailActor *trail;    /* 0x50 */
    float texture;                  /* 0x54 */
    char pad_58[0x3C];
    VEC3 origin;                    /* 0x94 */
} GCSLASER_Instance;

typedef struct GCSLASER_Config {
    char pad_00[0x3C];
    int trail;                      /* 0x3C */
    char pad_40[0x18];
    float segment;                  /* 0x58 */
    float width;                    /* 0x5C */
    float textureStep;              /* 0x60 */
    char pad_64[4];
    unsigned int color;             /* 0x68 */
    unsigned int key;               /* 0x6C */
} GCSLASER_Config;

typedef struct CameraFrame {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 position;                  /* 0x24 */
} CameraFrame;

extern CameraFrame D_L24_003A3078;
extern float sqrtf(float x);
extern void DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(float *low, float *high, const VEC3 *origin, const VEC3 *direction, float length, float radius);
extern void DRAW_AlignVertexBuffer__Fi(int alignment);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern DRAW_VertexUVColorPos *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int key, int flags);
extern GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(int index, const VEC3 *from, const VEC3 *to, const MATRIX3 *axes, GCS_FIRECRACKER_SortedTrailActor *trail);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 9.5367431640625e-07f)
        return 0;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
    return 1;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ void Turn(VEC2 *first, const VEC2 *turns)
{
    VEC2 *wave = first;
    VEC2 *end = first + 3;
    const VEC2 *turn = turns;

    do {
        float c = turn->x;
        float s = turn->y;
        float x = wave->x;
        float y = wave->y;

        wave->x = c * x - s * y;
        wave->y = c * y + s * x;
        wave++;
        turn++;
    } while (wave != end);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ unsigned char IsFull(int count)
{
    DRAW_AlignVertexBuffer__Fi(4);
    return DRAW_GetVertexBufferSpace__Fv() / sizeof(DRAW_VertexUVColorPos) < count;
}

/* A strip needs three vertices to show anything. */
static __inline__ int IsTooShort(int count)
{
    if (count < 3)
        return 1;
    return 0;
}

/* Writes one vertex of the strip. */
#define SET_VERTEX(v, u, w, tint, position) \
    do { \
        DRAW_VertexUVColorPos *out = (v); \
        out->s = (u); \
        out->t = (w); \
        out->color = (tint); \
        out->x = (position)->x; \
        out->y = (position)->y; \
        out->z = (position)->z; \
    } while (0)

GCS_FIRECRACKER_SortedTrailActor *GCSLASER_DrawTrail__FPC17GCSLASER_InstancePC4VEC3fPC15GCSLASER_ConfigfPC7MATRIX3(const GCSLASER_Instance *beam, const VEC3 *direction, float length, const GCSLASER_Config *style, float fade, const MATRIX3 *axes)
{
    const CameraFrame *frame = &D_L24_003A3078;
    VEC3 side;
    VEC2 waves[3];
    VEC3 across;
    VEC3 from;
    VEC3 to;
    VEC3 left;
    VEC3 right;
    float low;
    float high;
    GCS_FIRECRACKER_SortedTrailActor *trail = beam->trail;
    float segment;
    float texture_step;
    float distance;
    float texture;
    float rise;
    unsigned int color;
    int steps;
    int i;
    int j;
    int count;
    int index;
    DRAW_VertexUVColorPos *vertices;
    DRAW_VertexUVColorPos *v;

    Cross(&side, &frame->forward, direction);
    if (!Normalize(&side))
        return trail;
    segment = style->segment;
    {
        int k;

        for (k = 0; k < 3; k++)
            *(waves + k) = beam->waves[k];
    }
    steps = (int)(length / segment) + 1;
    DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(&low, &high, &beam->origin, direction, length, -0.5f);
    low = Max(low, (1.0f - fade) * length);
    if (low >= high)
        return trail;
    distance = 0.0f;
    for (i = 0; i < steps; i++) {
        if (distance >= low)
            break;
        Turn(waves, beam->turns);
        distance += segment;
    }
    texture_step = style->textureStep;
    texture = beam->texture + texture_step * i;
    count = (steps - i + 1) * 2;
    if (IsTooShort(count))
        return trail;
    if (IsFull(count))
        return trail;
    vertices = DRAW_GetVertexBuffer__Fv();
    color = style->color;
    across.x = style->width * side.x * fade;
    across.y = style->width * side.y * fade;
    across.z = style->width * side.z * fade;
    rise = waves[0].y;
    for (j = 1; j < 3; j++)
        rise += waves[j].y;
    AddScaled(&from, &beam->origin, direction, distance);
    AddScaled(&from, &from, &side, rise);
    SET_VERTEX(vertices, 0.05000000074505806f, texture, color, &from);
    SET_VERTEX(vertices + 1, 0.949999988079071f, texture, color, &from);
    texture += texture_step;
    distance += segment;
    v = vertices + 2;
    index = style->trail;
    for (; i < steps; i++) {
        float total;

        Turn(waves, beam->turns);
        total = waves[0].y;
        for (j = 1; j < 3; j++)
            total += waves[j].y;
        AddScaled(&to, &beam->origin, direction, distance);
        AddScaled(&to, &to, &side, total);
        left.x = to.x - across.x;
        left.y = to.y - across.y;
        left.z = to.z - across.z;
        right.x = to.x + across.x;
        right.y = to.y + across.y;
        right.z = to.z + across.z;
        SET_VERTEX(v, 0.05000000074505806f, texture, color, &left);
        SET_VERTEX(v + 1, 0.949999988079071f, texture, color, &right);
        texture += texture_step;
        v += 2;
        trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(index, &from, &to, axes, trail);
        from = to;
        distance = Min(distance + segment, length);
        if (distance >= high)
            break;
    }
    DRAW_PushMesh__FiUii(v - vertices, style->key, 0);
    return trail;
}
