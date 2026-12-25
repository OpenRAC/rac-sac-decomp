/* PostAnimCallback__11OrbnauticusP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the effect as a textured sphere at the configured position, turned towards the
 * camera's place in the world and tiled with the current texture scroll. The moby is not used.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct UV {
    float u;
    float v;
} UV;

typedef struct MATRIX43 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct OrbnauticusConfig {
    float scale;                    /* 0x00 */
    unsigned int color;             /* 0x04 */
    UV scrollSpeed;                 /* 0x08 */
    VEC3 pos;                       /* 0x10 */
} OrbnauticusConfig;

typedef struct Orbnauticus {
    char pad_00[0xC];
    const OrbnauticusConfig *config;        /* 0x0C */
    UV scroll;                      /* 0x10 */
} Orbnauticus;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const UV D_L15_002968D8;
extern unsigned int D_L15_0039E3B4;

extern float sqrtf(float x);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *forward, const VEC3 *upReference, const VEC3 *rightReference);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern void DRAW_DrawSphere__FPC8MATRIX43PC2UVT1UiUiiiff(const MATRIX43 *matrix, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int rings, int segments, float start, float end);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        Copy(out, fallback);
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void LookAlong(MATRIX43 *m, const VEC3 *forward, const MATRIX43 *camera)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->right, &m->up, forward, &camera->up, &camera->right);
    Copy(&m->forward, forward);
}

static __inline__ void Scale(MATRIX43 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, scale, scale, scale);
}

void PostAnimCallback__11OrbnauticusP4Moby(Orbnauticus *self, Moby *moby)
{
    UV tiling = D_L15_002968D8;
    MATRIX43 camera;
    VEC3 forward;
    MATRIX43 matrix;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&camera, GetCameraMatrix());
    NormalizeOr(&forward, &camera.pos, &camera.forward);
    LookAlong(&matrix, &forward, &camera);
    Copy(&matrix.pos, &self->config->pos);
    Scale(&matrix, self->config->scale);
    DRAW_DrawSphere__FPC8MATRIX43PC2UVT1UiUiiiff(&matrix, &self->scroll, &tiling, self->config->color, D_L15_0039E3B4, 6, 16, 0.0f, 3.14159274f);
}
