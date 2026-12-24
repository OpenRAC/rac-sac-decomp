/* TreehousePlasmaBall_DrawSphere__FPC4VEC3ff -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the ball's sphere at a position with one of its axes turned to the camera,
 * scaled by one radius up and by the other across.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    float u, v;
} UV;

struct DRAW_VertexUVPos;

typedef struct {
    struct DRAW_VertexUVPos *data;  /* 0x00 */
} VertexArray;

typedef struct {
    unsigned int value;             /* 0x00 */
} VertexCount;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern VertexArray D_L31_0038A370;
extern VertexCount D_L31_0038A374;
extern UV D_L31_00286AE0;
extern UV D_L31_00286AE8;
extern unsigned int g_tPB_sphereDrawMaterial;
extern float sqrtf(float x);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *uvOffset, const UV *uvScale, unsigned int color, unsigned int material, int cullMode);

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Direction(VEC3 *out, const VEC4 *to, const VEC3 *from, const VEC4 *fallback)
{
    float lengthSquared;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    lengthSquared = out->x * out->x + out->y * out->y + out->z * out->z;
    if (lengthSquared < 9.53674316e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSquared);

        out->x = scale * out->x;
        out->y = scale * out->y;
        out->z = scale * out->z;
    }
}

static __inline__ VEC3 *Row(MATRIX43 *matrix, int index)
{
    return &matrix->row[index];
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void TreehousePlasmaBall_DrawSphere__FPC4VEC3ff(const VEC3 *pos, float height, float width)
{
    MATRIX43 matrix;
    VEC3 forward;
    MATRIX4 *camera;

    VEC_SetIdentity__FP8MATRIX43(&matrix);
    camera = GetCameraMatrix();
    if (camera != 0) {
        Direction(&forward, &camera->row[3], pos, &camera->row[2]);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix.row[0], &matrix.row[1], &forward);
        Copy(Row(&matrix, 2), &forward);
        Copy(&matrix.row[3], pos);
        Scale(&matrix.row[1], height);
        Scale(&matrix.row[0], width);
        Scale(&matrix.row[2], width);
        DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(D_L31_0038A370.data, D_L31_0038A374.value, &matrix, &D_L31_00286AE0, &D_L31_00286AE8, 0x11D2C533, g_tPB_sphereDrawMaterial, 2);
    }
}
