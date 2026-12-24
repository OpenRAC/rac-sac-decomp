/* GasTrapController_DrawFog__FP4Moby -- 1088 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one large fog quad, facing the camera and just around it, with the
 * current fog opacity of the trap.
 *
 * The camera's update flag is tested twice, once to choose the matrix and once to
 * fetch it; the retail code performs both tests.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct FogVertex {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} FogVertex;

typedef struct GasTrapState {
    char pad_00[0x10];
    unsigned char fogAlpha;         /* 0x10 */
} GasTrapState;

typedef struct Moby {
    char pad_00[0x58];
    GasTrapState *state;            /* 0x58 */
} Moby;

#define FOG_VERTICES 6

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;
extern unsigned int D_L29_0027E824;     /* fog colour, without opacity */
extern unsigned int g_gtc_fogMat;

extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern FogVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

#define PUT_VERTEX(vertex, tu, tv, tint, corner)    \
    do {                                            \
        FogVertex *out = (vertex);                  \
        out->u = (tu);                              \
        out->v = (tv);                              \
        out->color = (tint);                        \
        out->pos.x = (corner).x;                    \
        out->pos.y = (corner).y;                    \
        out->pos.z = (corner).z;                    \
    } while (0)

void GasTrapController_DrawFog__FP4Moby(Moby *self)
{
    GasTrapState *state;
    MATRIX4 *camera;
    FogVertex *vertices;
    unsigned int color;
    VEC4 corner[4];

    if (DRAW_GetVertexBufferSpace__Fv() < FOG_VERTICES * sizeof(FogVertex))
        return;

    state = self->state;
    camera = GetCameraMatrix() != 0 ? GetCameraMatrix() : &g_identityMatrix;
    vertices = DRAW_GetVertexBuffer__Fv();
    color = (D_L29_0027E824 & 0xFFFFFF) | (state->fogAlpha << 24);

    AddScaled(&corner[0], &camera->row[3], &camera->row[0], 5.0f);
    AddScaled(&corner[1], &camera->row[3], &camera->row[0], 5.0f);
    SubScaled(&corner[2], &camera->row[3], &camera->row[0], 5.0f);
    SubScaled(&corner[3], &camera->row[3], &camera->row[0], 5.0f);

    AddScaled(&corner[0], &corner[0], &camera->row[1], 5.0f);
    SubScaled(&corner[1], &corner[1], &camera->row[1], 5.0f);
    AddScaled(&corner[2], &corner[2], &camera->row[1], 5.0f);
    SubScaled(&corner[3], &corner[3], &camera->row[1], 5.0f);

    AddScaled(&corner[0], &corner[0], &camera->row[2], 2.25f);
    AddScaled(&corner[1], &corner[1], &camera->row[2], 2.25f);
    AddScaled(&corner[2], &corner[2], &camera->row[2], 2.25f);
    AddScaled(&corner[3], &corner[3], &camera->row[2], 2.25f);

    PUT_VERTEX(&vertices[0], 0.0f, 0.0f, color, corner[0]);
    PUT_VERTEX(&vertices[1], 0.0f, 0.0f, color, corner[0]);
    PUT_VERTEX(&vertices[2], 0.0f, 1.0f, color, corner[1]);
    PUT_VERTEX(&vertices[3], 1.0f, 0.0f, color, corner[2]);
    PUT_VERTEX(&vertices[4], 1.0f, 1.0f, color, corner[3]);
    PUT_VERTEX(&vertices[5], 1.0f, 1.0f, color, corner[3]);
    DRAW_PushMesh__FiUii(FOG_VERTICES, g_gtc_fogMat, 0);
}
