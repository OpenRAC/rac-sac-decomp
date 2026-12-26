/* Walloper_DrawSphere__FPC4VEC3ffR2UV -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flickering energy sphere of the Walloper, turned towards the camera, and
 * scrolls its texture. The transformed gadget has its own texture and color.
 *
 * As in the original code, the matrix is first set to identity although all four of its
 * rows are written afterwards. The result of drawing the vertices is not used.
 */

typedef struct UV {
    float u;
    float v;
} UV;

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
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

struct DRAW_VertexUVPos;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned int g_walloper_sphereDrawMaterial;
extern int D_L03_003506B0;
extern int D_L03_003501F4;
extern struct DRAW_VertexUVPos *D_L03_003DDC08;
extern unsigned int D_L03_003DDC0C;
extern const UV D_L03_002D8578;

extern float sqrtf(float x);
extern int rand(void);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset,
    const UV *scale, unsigned int color, unsigned int material, int cull);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ VEC3 *Row(MATRIX43 *m, int i)
{
    return &m->row[i];
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Normalizes a vector, or takes the fallback when it is almost zero. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 9.5367431640625e-07f) {
        Copy(v, fallback);
    } else {
        float length = sqrtf(lengthSquared);

        Scale(v, 1.0f / length, v);
    }
}

/* Scales the axes of a matrix and moves it to a point. */
static __inline__ void ScaleAndPlace(MATRIX43 *m, float up, float left, float at, const VEC3 *pos)
{
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    float leftX = m->row[1].x * left;
    float leftY = m->row[1].y * left;
    float leftZ = m->row[1].z * left;
    float upX = m->row[0].x * up;
    float upY = m->row[0].y * up;
    float upZ = m->row[0].z * up;
    float atX = m->row[2].x * at;
    float atY = m->row[2].y * at;
    float atZ = m->row[2].z * at;

    m->row[3].x = x;
    m->row[3].y = y;
    m->row[3].z = z;
    m->row[1].x = leftX;
    m->row[1].y = leftY;
    m->row[1].z = leftZ;
    m->row[0].x = upX;
    m->row[0].y = upY;
    m->row[0].z = upZ;
    m->row[2].x = atX;
    m->row[2].y = atY;
    m->row[2].z = atZ;
}

static __inline__ int RandomRange(int low, int high)
{
    int range = high - low;

    return rand() % range + low;
}

/* Brings a value that left a range back in at the other end. */
static __inline__ void Wrap(float *value, float low, float high)
{
    float v = *value;

    if (v < low) {
        v = high - (low - v);
        *value = v;
    } else if (v > high) {
        v = v - high + low;
        *value = v;
    }
}

void Walloper_DrawSphere__FPC4VEC3ffR2UV(const VEC3 *pos, float width, float height, UV *scroll)
{
    MATRIX43 matrix;
    VEC3 forward;
    const MATRIX4 *camera;
    unsigned int alpha;
    unsigned int color;

    VEC_SetIdentity__FP8MATRIX43(&matrix);
    camera = GetCameraMatrix();
    Subtract(&forward, (const VEC3 *)&camera->row[3], pos);
    NormalizeOr(&forward, (const VEC3 *)&camera->row[2]);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix.row[0], &matrix.row[1], &forward);
    Copy(Row(&matrix, 2), &forward);
    ScaleAndPlace(&matrix, height, width, height, pos);
    alpha = RandomRange(17, 68);
    if (GADGET_IsTransformed__FUi(6)) {
        g_walloper_sphereDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_walloper_sphereDrawMaterial, D_L03_003506B0);
        color = (alpha << 24) | 0x33C5D2;
    } else {
        g_walloper_sphereDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_walloper_sphereDrawMaterial, D_L03_003501F4);
        color = (alpha << 24) | 0xD2C533;
    }
    DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L03_003DDC08, D_L03_003DDC0C, &matrix, scroll, &D_L03_002D8578, color, g_walloper_sphereDrawMaterial, 2);
    scroll->u += 0.07f;
    scroll->v += 0.03f;
    Wrap(&scroll->u, 0.0f, 1.0f);
    Wrap(&scroll->v, 0.0f, 1.0f);
}
