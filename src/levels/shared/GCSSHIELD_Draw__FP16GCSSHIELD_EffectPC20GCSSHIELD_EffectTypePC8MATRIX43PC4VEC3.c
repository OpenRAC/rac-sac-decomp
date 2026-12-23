/* GCSSHIELD_Draw__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43PC4VEC3 -- 2000 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a shield effect: a camera facing streak at every point of the shield,
 * then the shell in two layers, turned towards the camera and faded by the
 * strength and the damage flash of the effect.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct UV {
    float u;
    float v;
} UV;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 rot; /* 0x00 */
    VEC3 pos;    /* 0x24 */
} MATRIX43;

typedef struct DRAW_VertexUVColorPosF {
    UV uv;              /* 0x00 */
    unsigned int color; /* 0x08 */
    VEC3 pos;           /* 0x0C */
} DRAW_VertexUVColorPosF;

typedef struct DRAW_VertexUVColorPos DRAW_VertexUVColorPos;

typedef struct GCSSHIELD_Effect {
    char pad_00[0x68];
    float streakU;  /* 0x68 */
    UV shellOffset; /* 0x6C */
    float strength; /* 0x74 */
    float flash;    /* 0x78 */
    float size;     /* 0x7C */
} GCSSHIELD_Effect;

typedef struct GCSSHIELD_ShellLayer {
    unsigned int material; /* 0x00 */
    UV scale;              /* 0x04 */
    int field_0C;          /* 0x0C */
} GCSSHIELD_ShellLayer;

typedef struct GCSSHIELD_EffectConfig {
    const VEC3 *points;            /* 0x000 */
    int numPoints;                 /* 0x004 */
    char pad_008[0x17C];
    unsigned int streakMaterial;   /* 0x184 */
    float streakWidth;             /* 0x188 */
    float streakLength;            /* 0x18C */
    char pad_190[0x4];
    float shellSize;               /* 0x194 */
    char pad_198[0x28];
    unsigned int shellColor;       /* 0x1C0 */
    char pad_1C4[0xC];
    GCSSHIELD_ShellLayer layer[2]; /* 0x1D0 */
} GCSSHIELD_EffectConfig;

typedef struct GCSSHIELD_EffectType {
    const GCSSHIELD_EffectConfig *config;   /* 0x00 */
    char pad_04[0xC];
    float streakStepU;                      /* 0x10 */
    const DRAW_VertexUVColorPos *shellMesh; /* 0x14 */
    unsigned int shellMeshCount;            /* 0x18 */
} GCSSHIELD_EffectType;

extern const MATRIX43 D_L24_003A30A8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *refUp, const VEC3 *altUp);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern DRAW_VertexUVColorPosF *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);
extern void *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVColorPos *verts, unsigned int count, const MATRIX43 *m,
    const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cull);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x - b->x * t;
    out->y = a->y - b->y * t;
    out->z = a->z - b->z * t;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ unsigned char TryNormalize(VEC3 *out, const VEC3 *in)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;

    if (len2 < 9.5367431640625e-07f) {
        Copy(out, fallback);
    } else {
        float inv = 1.0f / sqrtf(len2);

        out->x = inv * in->x;
        out->y = inv * in->y;
        out->z = inv * in->z;
    }
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

#define SET_VERTEX(vertex, tu, tv, rgba, position) \
    do { \
        DRAW_VertexUVColorPosF *out = (vertex); \
        out->uv.u = (tu); \
        out->uv.v = (tv); \
        out->color = (rgba); \
        out->pos.x = (position)->x; \
        out->pos.y = (position)->y; \
        out->pos.z = (position)->z; \
    } while (0)

static __inline__ void DrawStreaks(const GCSSHIELD_Effect *self, const GCSSHIELD_EffectType *type, const GCSSHIELD_EffectConfig *config, const MATRIX43 *m, const VEC3 *axis)
{
    DRAW_VertexUVColorPosF *buffer = DRAW_GetVertexBuffer__Fv();
    DRAW_VertexUVColorPosF *vertex = buffer;
    float scale = Length(&m->rot.row[2]);
    float width = config->streakWidth * scale;
    float length = config->streakLength * scale;
    float u = self->streakU;
    float invScale = 1.0f / scale;
    float stepU = type->streakStepU;
    const VEC3 *point = config->points;
    const VEC3 *end = point + config->numPoints;

    const MATRIX43 *camera = &D_L24_003A30A8;

    for (; point != end; point++) {
        VEC3 offset;
        VEC3 worldAxis;
        VEC3 dir;
        VEC3 center;
        VEC3 toCamera;
        VEC3 side;

        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&offset, &m->rot, point);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&worldAxis, &m->rot, axis);
        Normalize(&dir, &offset);
        Add(&center, &m->pos, &offset);
        Subtract(&toCamera, &camera->pos, &center);
        Cross(&side, &dir, &toCamera);
        if (TryNormalize(&side, &side)) {
            VEC3 right;
            VEC3 left;
            VEC3 tip;
            float u0 = u + 0.0f;
            float u1 = u + 1.0f;

            SubtractScaled(&right, &center, &side, width);
            AddScaled(&left, &center, &side, width);
            AddScaled(&tip, &center, &dir, length + fabsf(Dot(&worldAxis, &dir)) * invScale);
            SET_VERTEX(&vertex[0], u0, 0.1f, 0xFFFFFFFF, &right);
            SET_VERTEX(&vertex[1], u0, 0.1f, 0xFFFFFFFF, &right);
            SET_VERTEX(&vertex[2], u0, 1.0f, 0xFFFFFFFF, &center);
            SET_VERTEX(&vertex[3], u1, 0.1f, 0xFFFFFFFF, &tip);
            SET_VERTEX(&vertex[4], u0, 0.1f, 0xFFFFFFFF, &left);
            SET_VERTEX(&vertex[5], u0, 0.1f, 0xFFFFFFFF, &left);
            vertex += 6;
            u += stepU;
        }
    }
    DRAW_PushMesh__FiUii(vertex - buffer, config->streakMaterial, 0);
}

static __inline__ void DrawShell(const GCSSHIELD_Effect *self, const GCSSHIELD_EffectType *type, const GCSSHIELD_EffectConfig *config, const MATRIX43 *m)
{
    float length = Length(&m->rot.row[2]);
    float size = self->size * config->shellSize * length;
    float strength = self->strength;
    float flash = self->flash;
    float fade = strength > 0.0f ? 1.0f - strength : 0.0f;
    VEC3 toShield;
    VEC3 forward;
    MATRIX43 shell;
    unsigned int color;
    int alpha0;
    int alpha1;
    const MATRIX43 *camera = &D_L24_003A30A8;

    Subtract(&toShield, &m->pos, &camera->pos);
    NormalizeOr(&forward, &toShield, &camera->rot.row[2]);
    Negate(&forward, &forward);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&shell.rot.row[0], &shell.rot.row[1], &forward,
                                          &camera->rot.row[1], &camera->rot.row[0]);
    Copy(&shell.rot.row[2], &forward);
    shell.pos = m->pos;
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &shell, size, size, size);
    color = config->shellColor;
    alpha0 = strength * 255.9f;
    alpha1 = Lerp(fade, 1.0f, flash) * 255.9f;
    if (alpha0 > 0) {
        DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            type->shellMesh, type->shellMeshCount, &shell, &self->shellOffset, &config->layer[0].scale,
            (color & 0xFFFFFF) | (alpha0 << 24), config->layer[0].material, 2);
    }
    if (alpha1 > 0) {
        DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            type->shellMesh, type->shellMeshCount, &shell, &self->shellOffset, &config->layer[1].scale,
            (color & 0xFFFFFF) | (alpha1 << 24), config->layer[1].material, 2);
    }
}

void GCSSHIELD_Draw__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43PC4VEC3(
    GCSSHIELD_Effect *self, const GCSSHIELD_EffectType *type, const MATRIX43 *m, const VEC3 *axis)
{
    const GCSSHIELD_EffectConfig *config = type->config;
    unsigned int numVertices = config->numPoints * 6;
    unsigned int size = numVertices * sizeof(DRAW_VertexUVColorPosF);

    if (DRAW_GetVertexBufferSpace__Fv() < size) {
        return;
    }
    DrawStreaks(self, type, config, m, axis);
    DrawShell(self, type, config, m);
}
