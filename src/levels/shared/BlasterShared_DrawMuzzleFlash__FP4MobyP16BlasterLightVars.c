/* BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars -- 2428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the muzzle flash of a blaster while its timer runs: three
 * camera-facing quads at the barrel, a glow, a spun core and a white centre.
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

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                          /* 0x5C */
} GadgetData;

typedef struct BlasterLightVars {
    float flashTime;                    /* 0x00 */
    char pad_04[0x18];
    float flashAngle;                   /* 0x1C */
    int unk_20;                         /* 0x20 */
} BlasterLightVars;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

extern const float D_L03_002D9050[];
extern unsigned int g_BlasterShared_muzzle_mat;
extern unsigned int g_BlasterShared_muzzle_mat2;
extern unsigned int g_BlasterShared_muzzle_mat3;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern FlashVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC4 *axis, float angle);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float sqrtf(float x);

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleAxis(VEC3 *out, const VEC4 *axis, float size)
{
    out->x = size * axis->x;
    out->y = size * axis->y;
    out->z = size * axis->z;
}

/* Gives an axis the wanted length. */
static __inline__ void SetLength(VEC3 *out, const VEC4 *axis, float length)
{
    float scale = length / Length(axis);

    ScaleAxis(out, axis, scale);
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

void BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars(Moby *self, BlasterLightVars *lights)
{
    int glowAlpha, coreAlpha, centerAlpha;
    unsigned int glowColor, coreColor, centerColor;
    FlashVertex *verts;
    MATRIX4 *camera;
    VEC3 side;
    VEC3 lift;
    VEC3 pos;
    VEC3 right;
    VEC3 up;
    VEC3 p0, p1, p2, p3;
    VEC3 d0, d1, d2, d3;
    VEC3 r0, r1, r2, r3;
    MATRIX4 spin;
    float u0, v0, u1, v1;

    if (lights->flashTime == 0.0f) {
        return;
    }
    glowAlpha = 200;
    coreAlpha = 255;
    centerAlpha = 255;
    if (lights->flashTime < 1.5f) {
        glowAlpha = 50;
        coreAlpha = 63;
        centerAlpha = 63;
    }
    if (GADGET_GetData__FUi(2)->level == 1) {
        glowColor = (glowAlpha << 24) | 0xFFA060;
        coreColor = (coreAlpha << 24) | 0xFFA060;
    } else {
        glowColor = (glowAlpha << 24) | 0x4080FF;
        coreColor = (coreAlpha << 24) | 0x4080FF;
    }
    centerColor = (centerAlpha << 24) | 0xFFFFFF;

    if (DRAW_GetVertexBufferSpace__Fv() < 18 * sizeof(FlashVertex)) {
        return;
    }
    verts = DRAW_GetVertexBuffer__Fv();
    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    SetLength(&side, &self->matrix.row[0], D_L03_002D9050[0]);
    SetLength(&lift, &self->matrix.row[1], D_L03_002D9050[1]);
    pos.x = side.x + lift.x + self->matrix.row[3].x;
    pos.y = side.y + lift.y + self->matrix.row[3].y;
    pos.z = side.z + lift.z + self->matrix.row[3].z;
    ScaleAxis(&right, &camera->row[0], 1.2f);
    ScaleAxis(&up, &camera->row[1], 1.2f);
    Add(&p0, &pos, &up);
    Sub(&p2, &pos, &up);
    Sub(&p1, &p0, &right);
    Sub(&p3, &p2, &right);
    Add(&p0, &p0, &right);
    Add(&p2, &p2, &right);
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    PUT_QUAD(verts, glowColor, p0, p1, p2, p3);
    verts += 6;
    DRAW_PushMesh__FiUii(6, g_BlasterShared_muzzle_mat, 0);

    Sub(&d0, &p0, &pos);
    Scale(&d0, &d0, 0.6f);
    Sub(&d1, &p1, &pos);
    Scale(&d1, &d1, 0.6f);
    Sub(&d2, &p2, &pos);
    Scale(&d2, &d2, 0.6f);
    Sub(&d3, &p3, &pos);
    Scale(&d3, &d3, 0.6f);
    VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&spin, &camera->row[2], lights->flashAngle);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r0, &spin, &d0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r1, &spin, &d1);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r2, &spin, &d2);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&r3, &spin, &d3);
    Add(&p0, &pos, &r0);
    Add(&p1, &pos, &r1);
    Add(&p2, &pos, &r2);
    Add(&p3, &pos, &r3);
    PUT_QUAD(verts, coreColor, p0, p1, p2, p3);
    verts += 6;
    DRAW_PushMesh__FiUii(6, g_BlasterShared_muzzle_mat2, 0);

    Scale(&d0, &d0, 0.7f);
    Add(&p0, &pos, &d0);
    Scale(&d1, &d1, 0.7f);
    Add(&p1, &pos, &d1);
    Scale(&d2, &d2, 0.7f);
    Add(&p2, &pos, &d2);
    Scale(&d3, &d3, 0.7f);
    Add(&p3, &pos, &d3);
    PUT_QUAD(verts, centerColor, p0, p1, p2, p3);
    DRAW_PushMesh__FiUii(6, g_BlasterShared_muzzle_mat3, 0);
    lights->flashTime -= 1.0f;
    if (lights->flashTime <= 0.1f) {
        lights->flashTime = 0.0f;
    }
}
