/* SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the burst at the end of a laser beam: one core card and a number of outer
 * cards, all at random angles and moved half a unit towards the camera.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct SecurityLaserEndBurstConfig {
    float coreSize; /* 0x00 */
    unsigned int coreColor; /* 0x04 */
    unsigned int numOuterCards; /* 0x08 */
    float outerSize; /* 0x0C */
    unsigned int outerColor; /* 0x10 */
} SecurityLaserEndBurstConfig;

struct DRAW_RenderContext;

extern MATRIX4 g_cam_worldMat;

extern float sqrtf(float x);
extern int rand(void);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(unsigned int material, int blend);
struct DRAW_Card;
extern struct DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const struct DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

static __inline__ const VEC4 *GetPosition(const MATRIX4 *m)
{
    return &m->pos;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float len2;
    float scale;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return RandomUnit() * range + min;
}

void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(const struct DRAW_RenderContext *context, const VEC3 *pos, const SecurityLaserEndBurstConfig *config, unsigned int material)
{
    VEC3 cardPos;
    unsigned int i;

    Subtract(&cardPos, GetPosition(&g_cam_worldMat), pos);
    SetLength(&cardPos, 0.5f);
    Add(&cardPos, &cardPos, pos);

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
        context, &cardPos, material, config->coreSize, config->coreSize, config->coreColor,
        RandomRange(-3.14159274f, 3.14159274f), 0, 0.0f, 1.0f, 0.0f, 1.0f);

    material = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 3);
    for (i = 0; i < config->numOuterCards; i++) {
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
            context, &cardPos, material, config->outerSize, config->outerSize, config->outerColor,
            RandomRange(-3.14159274f, 3.14159274f), 0, 0.0f, 1.0f, 0.0f, 1.0f);
    }
}
