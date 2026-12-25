/* func_L03_18CB30 -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one ring of a shock wave as an upright textured cylinder of the given
 * radius; a ring lower than the fade height is drawn more transparent. Each pair of
 * texture coordinates is cleared before its two values are written, and it is
 * copied through a second pair on its way to its final place, as in the retail.
 * The draw object that the drawing call returns is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct UV { float u, v; } UV;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;
typedef struct DrawObj DrawObj;

typedef struct WaveConfig {
    char pad_00[0x30];
    float fadeHeight;       /* 0x30 */
} WaveConfig;

typedef struct WaveRing {
    float u0;               /* 0x00 */
    float u1;               /* 0x04 */
    float speed;            /* 0x08 */
    float height;           /* 0x0C */
    unsigned int color;     /* 0x10 */
} WaveRing;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern DRAW_VertexUVPos *D_L03_0029697C;

extern int DRAW_GetCylinderVertexCount__Fi(int segments);
extern DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    unsigned int color, unsigned int material, int cullMode);

/* A pair of texture coordinates as a value. */
#define MAKE_UV(a, b) \
    ({ \
        UV result; \
        { \
            UV uv = {0.0f, 0.0f}; \
            uv.u = (a); \
            uv.v = (b); \
            result = uv; \
        } \
        result; \
    })

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

void func_L03_18CB30(unsigned int material, const WaveConfig *config, const VEC3 *pos, const WaveRing *ring,
                     float radius, int inside)
{
    int cullMode = !inside;
    UV uv0 = MAKE_UV(ring->u0, 1.0f - 0.95f);
    UV uv1 = MAKE_UV(ring->u1, 0.95f);
    float height = ring->height;
    float half = height * 0.5f;
    unsigned int color;
    MATRIX43 matrix;

    matrix.row[3].x = pos->x;
    matrix.row[3].y = pos->y;
    matrix.row[3].z = pos->z;
    matrix.row[3].y += half;
    Scale(&matrix.row[2], &G_UpVector, -half);
    Scale(&matrix.row[0], &G_LeftVector, radius);
    Scale(&matrix.row[1], &G_AtVector, radius);
    color = ring->color;
    if (height < config->fadeHeight) {
        float fade = height / config->fadeHeight;

        color = (color & 0x00FFFFFF) | ((int)(((color >> 24) & 0xFF) * fade) << 24);
    }
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L03_0029697C, DRAW_GetCylinderVertexCount__Fi(32), &matrix, &uv0, &uv1, color, material, cullMode);
}
