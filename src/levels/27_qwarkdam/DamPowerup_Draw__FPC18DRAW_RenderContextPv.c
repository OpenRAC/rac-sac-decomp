/* DamPowerup_Draw__FPC18DRAW_RenderContextPv -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bubble around a dam powerup: a textured sphere that faces the camera,
 * floats two units above the powerup, and is stretched along the direction in which it
 * wobbles while that direction slowly turns back to straight up.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[3]; } MATRIX3;
typedef struct { VEC3 right, up, at, pos; } MATRIX43;
typedef struct UV { float u, v; } UV;
typedef struct DRAW_VertexUVColorPos DRAW_VertexUVColorPos;
typedef struct DrawObj DrawObj;

/* The view of the frame: the projection matrix, then the camera matrix. */
typedef struct DRAW_RenderContext {
    float projection[4][4];                 /* 0x00 */
    struct { VEC3 xyz; float w; } view[4];  /* 0x40 */
} DRAW_RenderContext;

typedef struct PowerupState {
    char pad_00[0xA4];
    float textureOffset[2];                 /* 0xA4 */
    char pad_AC[0x24];
    VEC3 direction;                         /* 0xD0 */
    char pad_DC[0xC];
    float wobble;                           /* 0xE8 */
    char pad_EC[0x10];
    float wobbleSpeed;                      /* 0xFC */
    float scale;                            /* 0x100 */
} PowerupState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    PowerupState *state;                    /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern int D_L27_002B9EAC;
extern const UV D_L27_00241240;
extern unsigned int D_L27_0020BA6C;
extern const DRAW_VertexUVColorPos *D_L27_0020BA4C;
extern unsigned int D_L27_0020BA54;
extern float sqrtf(float x);
extern void VEC_MakeScaleMat__FP4VEC3N20fff(VEC3 *x, VEC3 *y, VEC3 *z, float sx, float sy, float sz);
extern void VEC_MultiplyMatrix3__FP8MATRIX43PC8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX43 *a, const MATRIX3 *b);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern DrawObj *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const DRAW_VertexUVColorPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cullMode);

static __inline__ void Vec3Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Vec3Mul(VEC3 *out, const VEC3 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

/* Moves the direction part of the way towards another. */
static __inline__ void LerpDirection(PowerupState *state, const VEC3 *b, float t)
{
    VEC3 *out = &state->direction;

    out->x = (b->x - state->direction.x) * t + state->direction.x;
    out->y = (b->y - state->direction.y) * t + state->direction.y;
    out->z = (b->z - state->direction.z) * t + state->direction.z;
}

static __inline__ void Vec3NormalizeSafe(VEC3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* A C++ bool result: a single byte. */
typedef struct Bool { unsigned char value; } Bool;

static __inline__ Bool IsNearZero(float x)
{
    Bool result;

    result.value = __builtin_fabsf(x) <= 1e-5f;
    return result;
}

static __inline__ void MakeScale(MATRIX3 *m, float x, float y, float z)
{
    VEC_MakeScaleMat__FP4VEC3N20fff(&m->row[0], &m->row[1], &m->row[2], x, y, z);
}

/* The matrix that lengthens things along a direction. The retail code also stores the scaled direction
   on the stack and never reads it back. */
static __inline__ void StretchMatrix(MATRIX3 *stretch, const VEC3 *direction, float amount)
{
    VEC3 size;

    Vec3Scale(&size, direction, amount);
    MakeScale(stretch, size.x + 1.0f, size.y + 1.0f, size.z + 1.0f);
}

static __inline__ void MatrixScale(MATRIX43 *m, float s)
{
    Vec3Mul(&m->right, &m->right, s);
    Vec3Mul(&m->up, &m->up, s);
    Vec3Mul(&m->at, &m->at, s);
}

void DamPowerup_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *arg)
{
    const Moby *moby = arg;
    PowerupState *state = moby->state;
    MATRIX43 matrix;

    {
        const VEC3 *axis = &context->view[0].xyz;
        float x = -axis->x;
        float y = -axis->y;
        float z = -axis->z;

        Vec3Negate(&matrix.at, &context->view[2].xyz);
        Vec3Set(&matrix.right, x, y, z);
        Vec3Copy(&matrix.up, &context->view[1].xyz);
    }
    matrix.pos.x = moby->pos.x;
    matrix.pos.z = moby->pos.z;
    matrix.pos.y = moby->pos.y + 2.0f;
    if (!IsNearZero(state->wobbleSpeed).value) {
        LerpDirection(state, &G_UpVector, 0.02f);
        Vec3NormalizeSafe(&state->direction);
        {
            MATRIX3 stretch;

            StretchMatrix(&stretch, &state->direction, state->wobble);
            VEC_MultiplyMatrix3__FP8MATRIX43PC8MATRIX43PC7MATRIX3(&matrix, &matrix, &stretch);
        }
    }
    MatrixScale(&matrix, state->scale);
    {
        UV offset = { state->textureOffset[0], state->textureOffset[1] };
        UV scale = D_L27_00241240;
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L27_002B9EAC, 0, 0, 1, 0, 0, 1, 5, 0);

        D_L27_0020BA6C = (D_L27_0020BA6C & 0xFFFFFF) | 0x5F000000;
        DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L27_0020BA4C, D_L27_0020BA54, &matrix, &offset, &scale, D_L27_0020BA6C, material, 2);
    }
}
