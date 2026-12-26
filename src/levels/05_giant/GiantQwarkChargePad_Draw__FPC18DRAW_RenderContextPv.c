/* GiantQwarkChargePad_Draw__FPC18DRAW_RenderContextPv -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the beam of the charge pad three times: the inner shell, a slightly
 * wider one scrolling the other way and a wide outer one, each with its own
 * texture offset.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct UV {
    float u; /* 0x00 */
    float v; /* 0x04 */
} UV;

typedef struct MATRIX43 {
    VEC3 row[3]; /* 0x00 */
    VEC3 pos;    /* 0x24 */
} MATRIX43;

typedef struct ChargePadState {
    float height; /* 0x00 */
    float radius; /* 0x04 */
} ChargePadState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    ChargePadState *state; /* 0x58 */
} Moby;

struct DRAW_RenderContext;
struct DRAW_VertexUVPos;

#define BEAM_TEXTURE 37
#define BEAM_VERTEX_COUNT 14

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern int g_ParticleTextureHandles[];
extern const UV D_L05_002373A0;
extern const struct DRAW_VertexUVPos *D_L05_00203414;
extern float D_L05_00203418;
extern float D_L05_0020341C;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix,
    const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cull);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetScaled(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void ScaleVector(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleRows(MATRIX43 *m, float scale)
{
    ScaleVector(&m->row[0], scale);
    ScaleVector(&m->row[1], scale);
    ScaleVector(&m->row[2], scale);
}

void GiantQwarkChargePad_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context,
                                                         void *object)
{
    Moby *moby = object;
    ChargePadState *state = moby->state;
    MATRIX43 matrix;
    UV scale;
    UV offset;
    unsigned int material;

    SetScaled(&matrix.row[2], &G_UpVector, state->height * -3.0f);
    SetScaled(&matrix.row[0], &G_LeftVector, state->radius * 6.0f);
    SetScaled(&matrix.row[1], &G_AtVector, state->radius * 6.0f);
    CopyVector(&matrix.pos, &moby->pos);
    matrix.pos.y += state->height * 3.0f * 0.5f;
    scale = D_L05_002373A0;
    offset = (UV){D_L05_00203418};
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[BEAM_TEXTURE], 0, 0, 1, 0, 0, 3, 2, 0);
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L05_00203414, BEAM_VERTEX_COUNT, &matrix, &offset, &scale, 0xFFFFFFFF, material, 2);

    ScaleRows(&matrix, 1.1f);
    offset.u = 1.0f - offset.u;
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L05_00203414, BEAM_VERTEX_COUNT, &matrix, &offset, &scale, 0xFFFFFFFF, material, 2);

    offset.u = D_L05_0020341C;
    ScaleRows(&matrix, 1.3f);
    ScaleVector(&matrix.row[2], 1.3f);
    matrix.pos.y = moby->pos.y + state->height * (3.0f * 1.3f * 1.3f);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[BEAM_TEXTURE]);
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L05_00203414, BEAM_VERTEX_COUNT, &matrix, &offset, &scale, 0xFFFFFFFF, material, 2);
}
