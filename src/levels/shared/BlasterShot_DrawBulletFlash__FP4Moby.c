/* BlasterShot_DrawBulletFlash__FP4Moby -- 2124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flash of a blaster bullet: three camera-facing quads around the
 * shot, a translucent glow, a smaller spinning core and a white centre.
 *
 * The retail code tests twice whether the camera has been updated, once to choose
 * the matrix and once more to fetch it; both tests are kept.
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

typedef struct FlashVertex {
    float u, v;                         /* 0x00 */
    unsigned int color;                 /* 0x08 */
    float x, y, z;                      /* 0x0C */
} FlashVertex;

typedef struct BlasterShotInfo {
    unsigned int glowColor;             /* 0x00 */
    unsigned int coreColor;             /* 0x04 */
    float flashSize;                    /* 0x08 */
    char pad_0C[0x3C];
} BlasterShotInfo;

typedef struct BlasterShotState {
    char pad_00[0x20];
    int kind;                           /* 0x20 */
    char pad_24[0x7C];
    float flashAngle;                   /* 0xA0 */
} BlasterShotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x18];
    BlasterShotState *state;            /* 0x58 */
} Moby;

extern BlasterShotInfo D_L03_002D6638[];
extern unsigned int g_BlasterShot_bullet_mat;
extern unsigned int g_BlasterShot_bullet_mat2;
extern unsigned int g_BlasterShot_bullet_mat3;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;

extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern FlashVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC4 *axis, float angle);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float floorf(float x);

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ScaleAxis(VEC3 *out, const VEC4 *axis, float size)
{
    out->x = size * axis->x;
    out->y = size * axis->y;
    out->z = size * axis->z;
}

#define PUT_VERTEX(ptr, tu, tv, tint, p) \
    do { \
        FlashVertex *vert = (ptr); \
        vert->u = (tu); \
        vert->v = (tv); \
        vert->color = (tint); \
        vert->x = (p).x; \
        vert->y = (p).y; \
        vert->z = (p).z; \
    } while (0)

/* Two triangles as one strip; the first and last corners are doubled. */
#define PUT_QUAD(verts, tint, a, b, c, d) \
    PUT_VERTEX(&(verts)[0], u0, v0, tint, a); \
    PUT_VERTEX(&(verts)[1], u0, v0, tint, a); \
    PUT_VERTEX(&(verts)[2], u0, v1, tint, b); \
    PUT_VERTEX(&(verts)[3], u1, v0, tint, c); \
    PUT_VERTEX(&(verts)[4], u1, v1, tint, d); \
    PUT_VERTEX(&(verts)[5], u1, v1, tint, d);

void BlasterShot_DrawBulletFlash__FP4Moby(Moby *self)
{
    BlasterShotState *state = self->state;
    unsigned int glowColor = D_L03_002D6638[state->kind].glowColor | 0xC8000000;
    unsigned int coreColor = D_L03_002D6638[state->kind].coreColor | 0xFF000000;
    unsigned int centerColor = 0xFFFFFFFF;
    FlashVertex *verts;
    MATRIX4 *camera;
    VEC3 pos;
    VEC3 right;
    VEC3 up;
    VEC3 p0, p1, p2, p3;
    VEC3 d0, d1, d2, d3;
    VEC3 r0, r1, r2, r3;
    MATRIX4 spin;
    float u0, v0, u1, v1;

    if (DRAW_GetVertexBufferSpace__Fv() < 18 * sizeof(FlashVertex)) {
        return;
    }
    verts = DRAW_GetVertexBuffer__Fv();
    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    Copy(&pos, &self->pos);
    ScaleAxis(&right, &camera->row[0], D_L03_002D6638[state->kind].flashSize);
    ScaleAxis(&up, &camera->row[1], D_L03_002D6638[state->kind].flashSize);
    Add(&p0, &pos, &up);
    Sub(&p1, &p0, &right);
    Add(&p0, &p0, &right);
    Sub(&p2, &pos, &up);
    Sub(&p3, &p2, &right);
    Add(&p2, &p2, &right);
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    PUT_QUAD(verts, glowColor, p0, p1, p2, p3);
    verts += 6;
    DRAW_PushMesh__FiUii(6, g_BlasterShot_bullet_mat, 0);

    Sub(&d0, &p0, &pos);
    Scale(&d0, &d0, 0.6f);
    Sub(&d1, &p1, &pos);
    Scale(&d1, &d1, 0.6f);
    Sub(&d2, &p2, &pos);
    Scale(&d2, &d2, 0.6f);
    Sub(&d3, &p3, &pos);
    Scale(&d3, &d3, 0.6f);
    VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&spin, &camera->row[2], state->flashAngle);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r0, &spin, &d0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r1, &spin, &d1);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r2, &spin, &d2);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r3, &spin, &d3);
    state->flashAngle = WrapAngle(state->flashAngle + 1.0f);
    Add(&p0, &pos, &r0);
    Add(&p1, &pos, &r1);
    Add(&p2, &pos, &r2);
    Add(&p3, &pos, &r3);
    PUT_QUAD(verts, coreColor, p0, p1, p2, p3);
    verts += 6;
    DRAW_PushMesh__FiUii(6, g_BlasterShot_bullet_mat2, 0);

    Scale(&d0, &d0, 0.9f);
    Add(&p0, &pos, &d0);
    Scale(&d1, &d1, 0.9f);
    Add(&p1, &pos, &d1);
    Scale(&d2, &d2, 0.9f);
    Add(&p2, &pos, &d2);
    Scale(&d3, &d3, 0.9f);
    Add(&p3, &pos, &d3);
    PUT_QUAD(verts, centerColor, p0, p1, p2, p3);
    DRAW_PushMesh__FiUii(6, g_BlasterShot_bullet_mat3, 0);
}
