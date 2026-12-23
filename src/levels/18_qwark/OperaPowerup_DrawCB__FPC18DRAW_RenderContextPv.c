/* OperaPowerup_DrawCB__FPC18DRAW_RenderContextPv -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flare of an opera powerup, one unit above the object.
 */

struct FLARE_Cluster;
struct DRAW_RenderContext;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    struct FLARE_Cluster *state;    /* 0x58 */
} Moby;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z;                  /* 0x08 */
    short pad_0E;
} DRAW_VertexUVColorPos;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
} FLARE_ClusterConfig;

typedef struct FlareConfig {
    unsigned int texture;           /* 0x00 */
    unsigned int material;          /* 0x04 */
    FLARE_ClusterConfig cluster;    /* 0x08 */
} FlareConfig;

extern FlareConfig g_AttentionGetter_flareConfig[3];
extern DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const struct DRAW_RenderContext *DRAW_GetRenderContext__Fb(int lorez);
extern DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const struct FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int cards, float size, float cosA, float sinA, const VEC3 *pos, int depth, const struct DRAW_RenderContext *render, unsigned int material);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void DrawFlare(const struct FLARE_Cluster *flare, const FlareConfig *config, float size, float cosA, float sinA, const VEC3 *pos, int depth)
{
    const FLARE_ClusterConfig *cluster = &config->cluster;
    unsigned int material = config->material;
    DRAW_VertexUVColorPos *vertices = FLARE_Draw2DBegin__Fii(1, 2);

    if (vertices) {
        const struct DRAW_RenderContext *render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
        int count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(vertices, flare, cluster, 2, size, cosA, sinA, pos, depth, render, material) - vertices;

        if (count)
            FLARE_Draw2DEnd__FiUi(count, material);
    }
}

void OperaPowerup_DrawCB__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *render, void *data)
{
    Moby *self = (Moby *)data;
    struct FLARE_Cluster *flare = self->state;
    VEC3 pos;

    Copy(&pos, &self->pos);
    pos.y += 1.0f;
    DrawFlare(flare, &g_AttentionGetter_flareConfig[0], 3.0f, 1.0f, 1.0f, &pos, 0);
}
