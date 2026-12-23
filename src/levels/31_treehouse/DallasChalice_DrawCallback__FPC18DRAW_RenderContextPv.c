/* DallasChalice_DrawCallback__FPC18DRAW_RenderContextPv -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glint of a chalice: a two-card flare at the position of the object,
 * with the first flare configuration of the attention getters.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FLARE_ClusterConfig {
    char pad_00[0x98];
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    int unk_00;                     /* 0x00 */
    unsigned int material;          /* 0x04 */
    FLARE_ClusterConfig clusters;   /* 0x08 */
} AttentionGetter_FlareConfig;

typedef struct FlareVertex {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z, w;               /* 0x08 */
} FlareVertex;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    void *state;                    /* 0x58 */
} Moby;

extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[3];
extern FlareVertex *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const void *DRAW_GetRenderContext__Fb(int offscreen);
extern FlareVertex *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(
    FlareVertex *vertices, const void *cluster, const FLARE_ClusterConfig *config, int cards,
    float size, float cosA, float sinA, const VEC3 *pos, int depth, const void *render,
    unsigned int material);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);

void DallasChalice_DrawCallback__FPC18DRAW_RenderContextPv(const void *context, void *data)
{
    Moby *moby = data;
    void *cluster = moby->state;
    const VEC3 *pos = &moby->pos;
    const AttentionGetter_FlareConfig *flare = g_AttentionGetter_flareConfig;
    const FLARE_ClusterConfig *config = &flare->clusters;
    unsigned int material = flare->material;
    const void *render;
    FlareVertex *vertices;
    int count;

    vertices = FLARE_Draw2DBegin__Fii(1, 2);
    if (vertices != 0) {
        render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
        count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(
                    vertices, cluster, config, 2, 1.0f, 1.0f, 1.0f, pos, 0, render,
                    material) - vertices;
        if (count != 0) {
            FLARE_Draw2DEnd__FiUi(count, material);
        }
    }
}
