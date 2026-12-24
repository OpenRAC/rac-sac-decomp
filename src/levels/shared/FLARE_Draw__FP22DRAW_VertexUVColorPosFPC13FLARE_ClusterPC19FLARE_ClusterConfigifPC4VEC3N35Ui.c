/* FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui -- 960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cards of a flare cluster as rotated 2D cards. Each card is moved a little
 * more along the view direction than the previous one.
 * Adapted from rac-sac-decomp src/levels/shared/FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi_L03.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct DRAW_RenderContext DRAW_RenderContext;

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPosF {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} DRAW_VertexUVColorPosF;

/* The state of one card of a flare. */
typedef struct FLARE_Card {
    float cosA, sinA;                       /* 0x00 */
    float size;                             /* 0x08 */
    float unk_0C;                           /* 0x0C */
} FLARE_Card;

typedef struct FLARE_Cluster {
    float size;                             /* 0x00 */
    char pad_04[0xC];
    FLARE_Card cards[1];                    /* 0x10 */
} FLARE_Cluster;

typedef struct FLARE_CardConfig {
    char pad_00[0x18];
    float size;                             /* 0x18 */
    unsigned int uv0;                       /* 0x1C */
    char pad_20[8];
    unsigned int uv1;                       /* 0x28 */
    unsigned int color;                     /* 0x2C */
    char pad_30[0x10];
} FLARE_CardConfig;

typedef struct FLARE_ClusterConfig {
    float size;                             /* 0x00 */
    float spacing;                          /* 0x04 */
    char pad_08[0x10];
    FLARE_CardConfig cards[1];              /* 0x18 */
} FLARE_ClusterConfig;

/* The fields of a material number. */
typedef struct DRAW_MaterialBits {
    unsigned int unk_00 : 20;
    unsigned int texture : 12;
} DRAW_MaterialBits;

extern unsigned int TEXMGR_GetWidth__FUi(unsigned int texture);
extern unsigned int TEXMGR_GetHeight__FUi(unsigned int texture);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

DRAW_VertexUVColorPosF *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(DRAW_VertexUVColorPosF *vertices, const FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int cards, float size, const VEC3 *right, const VEC3 *up, const VEC3 *front, const VEC3 *pos, unsigned int material)
{
    const DRAW_MaterialBits *bits = (const DRAW_MaterialBits *)&material;
    float clusterSize = size * (config->size + cluster->size);
    float spacing = clusterSize * config->spacing;
    float stepX = spacing * front->x;
    float stepY = spacing * front->y;
    float stepZ = spacing * front->z;
    const FLARE_Card *card = cluster->cards;
    const FLARE_Card *end = card + cards;
    const FLARE_CardConfig *cardConfig = config->cards;
    float posX = pos->x;
    float posY = pos->y;
    float posZ = pos->z;

    do {
        float half = clusterSize * (cardConfig->size + card->size);
        float cosA = half * card->cosA;
        float sinA = half * card->sinA;
        VEC3 center;
        unsigned int uv0 = cardConfig->uv0;
        unsigned int uv1;

        center.x = posX;
        center.y = posY;
        center.z = posZ;
        uv1 = cardConfig->uv1;
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &center, material, half, half, cardConfig->color, cosA, sinA, 0,
            (float)(uv0 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
            (float)(uv1 & 0xFFFF) / (float)TEXMGR_GetWidth__FUi(bits->texture),
            (float)((uv0 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture),
            (float)((uv1 >> 16) & 0xFFFF) / (float)TEXMGR_GetHeight__FUi(bits->texture));
        posX += stepX;
        posY += stepY;
        posZ += stepZ;
        card++;
        cardConfig++;
    } while (card != end);
    return vertices;
}
