/* Kingpin_TypePreDrawBegin__FPC8MobyType -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the alert mark above the kingpin while he notices something: a turned card
 * behind and, on it, a sign that depends on how alarmed he is. All values of the
 * render context are fetched although only the last matrix column is used, and the
 * texture size is asked for but never read. The results of both card calls are dropped.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/ExpatGuard_TypePreDrawBegin__FPC8MobyType.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DRAW_RenderContext {
    float m[4][4];                  /* 0x00 */
    char pad_40[0x80];
    float centerX;                  /* 0xC0 */
    float centerY;                  /* 0xC4 */
    float centerZ;                  /* 0xC8 */
    float limitX;                   /* 0xCC */
    float limitY;                   /* 0xD0 */
    float scaleX;                   /* 0xD4 */
    float scaleY;                   /* 0xD8 */
} DRAW_RenderContext;

typedef struct KingpinVars {
    char pad_00[0x90];
    int alertLevel;                 /* 0x90 */
    char pad_94[8];
    unsigned char noticed;          /* 0x9C */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    KingpinVars *vars;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct DRAW_Card DRAW_Card;

typedef struct Material {
    unsigned int id;                /* 0x00 */
} Material;

extern Material D_L10_003B5ACC;
extern Material D_L10_003B5AD0;
extern Material D_L10_003B5AD4;

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
    const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width,
    float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);
extern DRAW_Card *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(
    const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width,
    float height, unsigned int color, int index, float u0, float v0, float u1, float v1);

/* Leaves for the label when a point is not in front of the camera. */
#define SKIP_IF_BEHIND(p, label) \
    do { \
        float w = (p).x * m03 + (p).y * m13 + (p).z * m23 + m33; \
        if (w < 1.0f) \
            goto label; \
    } while (0)

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Raise(VEC3 *v, float height)
{
    v->y += height;
}

static __inline__ unsigned int GetMaterial(const Material *material)
{
    return material->id;
}

/* The sign for a kingpin that has reached the given alert level, or the other one. */
static __inline__ unsigned int SelectSign(const KingpinVars *vars, int level)
{
    if (vars->alertLevel == level)
        return GetMaterial(&D_L10_003B5AD0);
    return GetMaterial(&D_L10_003B5AD4);
}

void Kingpin_TypePreDrawBegin__FPC8MobyType(const MobyType *type)
{
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    int width, height;
    Moby *moby;
    Moby *end;

    centerX = DRAW_GetRenderContext__Fb(0)->centerX;
    centerY = DRAW_GetRenderContext__Fb(0)->centerY;
    centerZ = DRAW_GetRenderContext__Fb(0)->centerZ;
    limitX = DRAW_GetRenderContext__Fb(0)->limitX;
    limitY = DRAW_GetRenderContext__Fb(0)->limitY;
    scaleX = DRAW_GetRenderContext__Fb(0)->scaleX;
    scaleY = DRAW_GetRenderContext__Fb(0)->scaleY;
    m00 = DRAW_GetRenderContext__Fb(0)->m[0][0];
    m01 = DRAW_GetRenderContext__Fb(0)->m[0][1];
    m02 = DRAW_GetRenderContext__Fb(0)->m[0][2];
    m03 = DRAW_GetRenderContext__Fb(0)->m[0][3];
    m10 = DRAW_GetRenderContext__Fb(0)->m[1][0];
    m11 = DRAW_GetRenderContext__Fb(0)->m[1][1];
    m12 = DRAW_GetRenderContext__Fb(0)->m[1][2];
    m13 = DRAW_GetRenderContext__Fb(0)->m[1][3];
    m20 = DRAW_GetRenderContext__Fb(0)->m[2][0];
    m21 = DRAW_GetRenderContext__Fb(0)->m[2][1];
    m22 = DRAW_GetRenderContext__Fb(0)->m[2][2];
    m23 = DRAW_GetRenderContext__Fb(0)->m[2][3];
    m30 = DRAW_GetRenderContext__Fb(0)->m[3][0];
    m31 = DRAW_GetRenderContext__Fb(0)->m[3][1];
    m32 = DRAW_GetRenderContext__Fb(0)->m[3][2];
    m33 = DRAW_GetRenderContext__Fb(0)->m[3][3];
    DRAW_GetTextureSize__FPiT0i(&width, &height, GetMaterial(&D_L10_003B5ACC) >> 20);
    moby = type->mobys;
    end = moby + type->numMobys;
    for (; moby != end; moby++) {
        KingpinVars *vars;
        VEC3 pos;
        unsigned int sign;

        if (!(moby->flags & 1))
            continue;
        vars = moby->vars;
        if (!vars->noticed)
            continue;
        Copy(&pos, &moby->pos);
        Raise(&pos, 1.85f);
        SKIP_IF_BEHIND(pos, next);
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
            0, &pos, GetMaterial(&D_L10_003B5ACC), 0.5f, 0.5f, 0xFFFFFFFF, -90.0f, 0, 1.0f, 0.0f, 0.0f, 1.0f);
        sign = SelectSign(vars, 3);
        DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(
            0, &pos, sign, 0.5f, 0.5f,
            0xFFFFFFFF, 0, 0.0f, 1.0f, 1.0f, 0.0f);
    next:;
    }
}
