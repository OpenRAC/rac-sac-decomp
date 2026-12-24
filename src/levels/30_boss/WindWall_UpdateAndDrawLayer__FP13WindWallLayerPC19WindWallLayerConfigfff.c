/* WindWall_UpdateAndDrawLayer__FP13WindWallLayerPC19WindWallLayerConfigfff -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns one layer of the wind wall a step further and draws it with the given
 * fade, radius scale and height.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;

typedef struct WindWallLayer {
    VEC2 direction;                 /* 0x00 */
    float stepSine;                 /* 0x08 */
    float stepCosine;               /* 0x0C */
} WindWallLayer;

typedef struct WindWallLayerConfig {
    unsigned int material;          /* 0x00 */
    int texture;                    /* 0x04 */
    float height;                   /* 0x08 */
    float radius;                   /* 0x0C */
    unsigned int color;             /* 0x10 */
    const DRAW_VertexUVPos **vertices;    /* 0x14 */
    unsigned int vertexCount;       /* 0x18 */
    VEC2 uvScale;                   /* 0x1C */
    VEC2 uvOffset;                  /* 0x24 */
    float bottom;                   /* 0x2C */
} WindWallLayerConfig;

extern int g_ParticleTextureHandles[];
extern VEC3 G_ZeroVector;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const VEC2 *uvOffset,
    const VEC2 *uvScale, unsigned int color, unsigned int material, int cullMode);

static __inline__ void Rotate(VEC2 *v, float cosine, float sine)
{
    float x = v->x;
    float y = v->y;

    v->x = x * cosine - y * sine;
    v->y = y * cosine + x * sine;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int LerpInt(int from, int to, float t)
{
    return (int)((to - from) * t) + from;
}

void WindWall_UpdateAndDrawLayer__FP13WindWallLayerPC19WindWallLayerConfigfff(
    WindWallLayer *layer, const WindWallLayerConfig *config, float fade, float radiusScale, float height)
{
    MATRIX43 matrix;
    VEC2 uvScale;
    float radius;
    float sine;
    float cosine;
    unsigned int material;
    unsigned int color;

    Rotate(&layer->direction, layer->stepCosine, layer->stepSine);
    radius = config->radius * radiusScale;
    height *= config->height;
    sine = layer->direction.y * radius;
    cosine = layer->direction.x * radius;
    SetVec3(&matrix.row[2], 0.0f, height, 0.0f);
    SetVec3(&matrix.row[0], sine, 0.0f, cosine);
    SetVec3(&matrix.row[1], cosine, 0.0f, -sine);
    Copy(&matrix.row[3], &G_ZeroVector);
    matrix.row[3].y += height + config->bottom;

    material = DRAW_SetMaterialTexHandle__FUii(config->material, g_ParticleTextureHandles[config->texture]);
    uvScale = config->uvScale;
    uvScale.x *= radiusScale * 0.5f;
    color = config->color;
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        *config->vertices, config->vertexCount, &matrix, &config->uvOffset, &uvScale,
        (color & 0xFFFFFF) | (LerpInt(color >> 24, 0, fade) << 24), material, 2);
}
