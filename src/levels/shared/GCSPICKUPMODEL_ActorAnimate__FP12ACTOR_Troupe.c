/* GCSPICKUPMODEL_ActorAnimate__FP12ACTOR_Troupe -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flare of every pickup in a troupe. Each flare is moved away from the
 * camera by half the size of its pickup, along the line of sight, or along the
 * camera axis when the two positions coincide.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_128050.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 left;
    VEC3 up;            /* 0x0C */
    VEC3 forward;       /* 0x18 */
    VEC3 position;      /* 0x24 */
} Frame;

typedef struct FLARE_Cluster {
    char data[0x30];
} FLARE_Cluster;

typedef struct GCSPICKUPMODEL_Actor {
    char pad_00[4];
    float size;             /* 0x04 */
    char pad_08[0x3C];
    VEC3 position;          /* 0x44 */
    char pad_50[0x24];
    FLARE_Cluster flare;    /* 0x74 */
} GCSPICKUPMODEL_Actor;

typedef struct ACTOR_Group {
    struct ACTOR_Group *next;       /* 0x00 */
    char pad_04[8];
    GCSPICKUPMODEL_Actor *actors;   /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Group;

typedef struct GCSPICKUPMODEL_Config {
    char pad_00[0xC];
    int flare;              /* 0x0C */
    float flareScale;       /* 0x10 */
    float cosA;             /* 0x14 */
    float sinA;             /* 0x18 */
} GCSPICKUPMODEL_Config;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Group *groups;            /* 0x08 */
    char pad_0C[0x28];
    GCSPICKUPMODEL_Config *config;  /* 0x34 */
} ACTOR_Troupe;

typedef struct FLARE_ClusterConfig {
    char data[0x98];
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;           /* 0x00 */
    unsigned int material;          /* 0x04 */
    FLARE_ClusterConfig cluster;    /* 0x08 */
} AttentionGetter_FlareConfig;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    unsigned int pos[2];            /* 0x08 */
} DRAW_VertexUVColorPos;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[];
extern Frame D_L24_003A30A8;

extern float sqrtf(float x);
extern DRAW_VertexUVColorPos *FLARE_Draw2DBegin__Fii(int clusters, int cards);
extern void FLARE_Draw2DEnd__FiUi(int count, unsigned int material);
extern int DRAW_IsMaterialLorez__FUi(unsigned int material);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int lorez);
extern DRAW_VertexUVColorPos *FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(DRAW_VertexUVColorPos *vertices, const FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int cards, float size, float cosA, float sinA, const VEC3 *pos, int depth, const DRAW_RenderContext *render, unsigned int material);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The unit vector of a direction, or the fallback when it is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float inv = 1.0f / sqrtf(square);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void GCSPICKUPMODEL_ActorAnimate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    Frame *camera = &D_L24_003A30A8;
    GCSPICKUPMODEL_Config *config = troupe->config;
    ACTOR_Group *group;

    for (group = troupe->groups; group != 0; group = group->next) {
        GCSPICKUPMODEL_Actor *actor = group->actors;
        GCSPICKUPMODEL_Actor *end = actor + group->count;

        for (; actor != end; actor++) {
            VEC3 away;
            VEC3 direction;
            VEC3 pos;
            unsigned int material;
            const FLARE_Cluster *flare;
            const FLARE_ClusterConfig *cluster;
            float size;
            float cosA;
            float sinA;
            DRAW_VertexUVColorPos *vertices;

            Sub(&away, &actor->position, &camera->position);
            NormalizeOr(&direction, &away, &camera->forward);
            AddScaled(&pos, &actor->position, &direction, actor->size * 0.5f);
            material = g_AttentionGetter_flareConfig[config->flare].material;
            flare = &actor->flare;
            cluster = &g_AttentionGetter_flareConfig[config->flare].cluster;
            size = actor->size * config->flareScale;
            cosA = config->cosA;
            sinA = config->sinA;
            vertices = FLARE_Draw2DBegin__Fii(1, 2);
            if (vertices) {
                const DRAW_RenderContext *render = DRAW_GetRenderContext__Fb(DRAW_IsMaterialLorez__FUi(material));
                int count = FLARE_Draw2D__FP21DRAW_VertexUVColorPosPC13FLARE_ClusterPC19FLARE_ClusterConfigifffPC4VEC3iPC18DRAW_RenderContextUi(vertices, flare, cluster, 2, size, cosA, sinA, &pos, 0, render, material) - vertices;

                if (count) {
                    FLARE_Draw2DEnd__FiUi(count, material);
                }
            }
        }
    }
}
