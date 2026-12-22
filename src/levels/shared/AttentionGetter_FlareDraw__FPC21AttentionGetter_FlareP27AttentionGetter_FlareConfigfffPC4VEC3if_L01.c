/* AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lens flare of an attention getter. The flare is moved along the line of sight, by
 * the given distance, so that the object it belongs to does not hide it.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

extern float sqrtf(float x);
typedef struct AttentionGetter_Flare AttentionGetter_Flare;

/* One vertex of a flare. */
typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    unsigned int pos[2];                    /* 0x08 */
} DRAW_VertexUVColorPos;

typedef struct FLARE_ClusterConfig {
    float baseSize;                         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
    FLARE_ClusterConfig cluster;            /* 0x08 */
} AttentionGetter_FlareConfig;

extern MATRIX4 g_cam_worldMat;
extern DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int lorez);
extern DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const AttentionGetter_Flare *cluster, const FLARE_ClusterConfig *config, int cards, float size, float cosA, float sinA, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return &g_cam_worldMat;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

void AttentionGetter_FlareDraw__FPC21AttentionGetter_FlareP27AttentionGetter_FlareConfigfffPC4VEC3if(const AttentionGetter_Flare *flare, AttentionGetter_FlareConfig *config, float size, float cosA, float sinA, const VEC3 *pos, int depth, float distance)
{
    const MATRIX4 *camera = GetCameraMatrix();
    const VEC3 *front = (const VEC3 *)camera->m[2];
    VEC3 toFlare;
    VEC3 direction;
    VEC3 center;
    const FLARE_ClusterConfig *cluster;
    unsigned int material;
    DRAW_VertexUVColorPos *vertices;

    Sub(&toFlare, pos, (const VEC3 *)camera->m[3]);
    NormalizeOr(&direction, &toFlare, front);
    AddScaled(&center, pos, &direction, distance);
    cluster = &config->cluster;
    material = config->material;
    vertices = FLARE_Draw2DBegin__Fii(1, 2);
    if (vertices) {
        const DRAW_RenderContext *render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
        int count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(vertices, flare, cluster, 2, size, cosA, sinA, &center, depth, render, material) - vertices;

        if (count) {
            FLARE_Draw2DEnd__FiUi(count, material);
        }
    }
}
