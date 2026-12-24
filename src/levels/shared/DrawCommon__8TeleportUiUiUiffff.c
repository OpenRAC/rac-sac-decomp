/* DrawCommon__8TeleportUiUiUiffff -- 1368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one layer of the teleport effect: a textured quad facing the camera,
 * moved a little towards it, that reaches from one height along the moby's
 * up axis to another. The retail code tests the camera flag twice in a row and
 * adds the left texture coordinate, zero, to the vertical offset; both are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct Teleport {
    char pad_00[0x20];
    Moby *moby;                     /* 0x20 */
} Teleport;

typedef struct Vertex {
    float u, v;                     /* 0x00 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
} Vertex;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *in, float k)
{
    out->x += in->x * k;
    out->y += in->y * k;
    out->z += in->z * k;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float scale = length / Length(in);

    Scale(out, in, scale);
}

static __inline__ void SetVertex(Vertex *vertex, float u, float v, unsigned int color,
                                 const VEC3 *pos)
{
    vertex->u = u;
    vertex->v = v;
    vertex->color = color;
    vertex->pos.x = pos->x;
    vertex->pos.y = pos->y;
    vertex->pos.z = pos->z;
}

#define PUT_VERTEX(index, u, v, color, pos) \
    do { \
        SetVertex(&vertex[index], u, v, color, pos); \
    } while (0)

void DrawCommon__8TeleportUiUiUiffff(Teleport *self, unsigned int material, unsigned int topColor,
                                     unsigned int bottomColor, float halfWidth, float vOffset,
                                     float top, float bottom)
{
    VEC3 up;
    VEC3 topOffset;
    VEC3 bottomOffset;
    VEC3 pos;
    VEC3 toCamera;
    VEC3 topLeft;
    VEC3 bottomLeft;
    VEC3 topRight;
    VEC3 bottomRight;
    VEC3 side;
    Vertex *vertex;
    const MATRIX4 *camera;
    float left;
    float right;
    float topV;
    float bottomV;

    if (DRAW_GetVertexBufferSpace__Fv() < 6 * sizeof(Vertex)) {
        return;
    }
    vertex = DRAW_GetVertexBuffer__Fv();
    camera = CameraMatrix() ? CameraMatrix() : &g_identityMatrix;

    Copy(&up, (VEC3 *)&self->moby->matrix.row[1]);
    SetLength(&topOffset, &up, top);
    SetLength(&bottomOffset, &up, bottom);
    Copy(&pos, (VEC3 *)&self->moby->matrix.row[3]);
    AddScaled(&pos, (VEC3 *)&camera->row[0], halfWidth);
    Subtract(&toCamera, (VEC3 *)&self->moby->matrix.row[3], (VEC3 *)&camera->row[3]);
    if (toCamera.x != 0.0f || toCamera.z != 0.0f) {
        toCamera.y = 0.0f;
        SetLength(&toCamera, &toCamera, -1.3f);
        Add(&pos, &pos, &toCamera);
    }
    Add(&topLeft, &pos, &topOffset);
    Add(&bottomLeft, &pos, &bottomOffset);
    SetLength(&side, (VEC3 *)&camera->row[0], halfWidth * -2.0f);
    Add(&side, &side, &pos);
    Add(&topRight, &side, &topOffset);
    Add(&bottomRight, &side, &bottomOffset);

    left = 0.0f;
    right = 1.0f;
    topV = vOffset + left;
    bottomV = vOffset + right;
    PUT_VERTEX(0, left, topV, topColor, &topLeft);
    PUT_VERTEX(1, left, topV, topColor, &topLeft);
    PUT_VERTEX(2, left, bottomV, bottomColor, &bottomLeft);
    PUT_VERTEX(3, right, topV, topColor, &topRight);
    PUT_VERTEX(4, right, bottomV, bottomColor, &bottomRight);
    PUT_VERTEX(5, right, bottomV, bottomColor, &bottomRight);
    DRAW_PushMesh__FiUii(6, material, 0);
}
