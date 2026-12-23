/* GiantQwarkBlaster_CylinderUpdate__FP8CylinderPC14CylinderConfigPC8MATRIX43fUi -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scrolls the texture of a flash cylinder and draws it, scaled and faded by its
 * progress t.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;
    short x, y, z;
} DRAW_VertexUVPos;

typedef struct UV {
    float u, v;
} UV;

typedef struct Cylinder {
    UV offset;                  /* 0x00 */
} Cylinder;

typedef struct CylinderConfig {
    UV tiling;                  /* 0x00 */
    float uSpeed;               /* 0x08 */
    float vSpeed;               /* 0x0C */
    float startScale;           /* 0x10 */
    float endScale;             /* 0x14 */
    float startAlpha;           /* 0x18 */
    float endAlpha;             /* 0x1C */
} CylinderConfig;

typedef struct MaterialRef {
    unsigned int handle;
} MaterialRef;

typedef struct TextureRef {
    int handle;
} TextureRef;

extern MaterialRef g_gqbFlashMaterial;
extern TextureRef D_L05_002AFA18;                     /* flash texture */
extern DRAW_VertexUVPos *D_L05_00203394;        /* cylinder vertices */

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *m, const UV *offset,
    const UV *tiling, unsigned int color, unsigned int material, int cullMode);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void ScaleVector(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void GiantQwarkBlaster_CylinderUpdate__FP8CylinderPC14CylinderConfigPC8MATRIX43fUi(
    Cylinder *self, const CylinderConfig *config, const MATRIX43 *matrix, float t, unsigned int material)
{
    MATRIX43 m;
    float scale;
    float alpha;
    unsigned int color;

    self->offset.u += config->uSpeed;
    self->offset.v += config->vSpeed;
    scale = Lerp(config->startScale, config->endScale, t);
    alpha = Lerp(config->startAlpha, config->endAlpha, t);
    m = *matrix;
    ScaleVector(&m.row[0], scale);
    ScaleVector(&m.row[1], scale);
    color = ((int)alpha << 24) | 0xFFFFFF;
    g_gqbFlashMaterial.handle =
        DRAW_SetMaterialTexHandle__FUii(g_gqbFlashMaterial.handle, D_L05_002AFA18.handle);
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L05_00203394, DRAW_GetCylinderVertexCount__Fi(16), &m, &self->offset, &config->tiling,
        color, material, 2);
}
