/* BlasterShot_DrawBulletTrail__FP4Moby -- 2556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the trail of a blaster bullet as two camera-facing ribbons, a wide one
 * in three sections and a narrow core, then scrolls the texture and lengthens
 * the trail.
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

typedef struct TrailVertex {
    float u, v;                         /* 0x00 */
    unsigned int color;                 /* 0x08 */
    float x, y, z;                      /* 0x0C */
} TrailVertex;

typedef struct BlasterShotInfo {
    char pad_00[0x0C];
    unsigned int trailHeadColor;        /* 0x0C */
    unsigned int trailTailColor;        /* 0x10 */
    unsigned int coreHeadColor;         /* 0x14 */
    unsigned int coreTailColor;         /* 0x18 */
    float trailWidth;                   /* 0x1C */
    float coreWidth;                    /* 0x20 */
    char pad_24[0x24];
} BlasterShotInfo;

typedef struct BlasterShotState {
    char pad_00[0x20];
    int kind;                           /* 0x20 */
    char pad_24[0x80];
    float trailLength;                  /* 0xA4 */
    float trailScroll;                  /* 0xA8 */
} BlasterShotState;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x18];
    BlasterShotState *state;            /* 0x58 */
} Moby;

extern const BlasterShotInfo D_L03_002D6638[];
extern unsigned int g_BlasterShot_trail_mat;
extern unsigned int g_BlasterShot_trail_mat2;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;

extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern TrailVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);
extern float sqrtf(float x);

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Cross(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const VEC3 *a)
{
    return a->x * a->x + a->y * a->y + a->z * a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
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

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void ScaleTo(VEC3 *out, const VEC3 *a, float length)
{
    Scale(out, a, length / sqrtf(LengthSquared(a)));
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *a, float length)
{
    float lengthSquared = LengthSquared(a);

    if (!(lengthSquared < 9.53674316e-07f)) {
        Scale(out, a, length / sqrtf(lengthSquared));
    }
}

#define PUT_VERTEX(ptr, tu, tv, tint, p) \
    do { \
        TrailVertex *vert = (ptr); \
        vert->u = (tu); \
        vert->v = (tv); \
        vert->color = (tint); \
        vert->x = (p).x; \
        vert->y = (p).y; \
        vert->z = (p).z; \
    } while (0)

void BlasterShot_DrawBulletTrail__FP4Moby(Moby *self)
{
    BlasterShotState *state = self->state;
    TrailVertex *verts;
    MATRIX4 *camera;
    VEC3 side;
    VEC3 offset;
    VEC3 p0, p1, p2, p3, p4, p5, p6, p7;
    VEC3 tail;
    float scroll;
    float u0, v0, u1, v1;
    unsigned int headColor, tailColor;

    if (DRAW_GetVertexBufferSpace__Fv() < 20 * sizeof(TrailVertex)) {
        return;
    }
    verts = DRAW_GetVertexBuffer__Fv();
    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    scroll = state->trailScroll;
    Cross(&side, &camera->row[2], &self->forward);
    if (LengthSquared(&side) < 9.53674316e-07f) {
        Copy(&side, &self->up);
    }
    ScaleTo(&offset, &side, D_L03_002D6638[state->kind].trailWidth);
    Add(&p0, (VEC3 *)&self->pos, &offset);
    Sub(&p1, (VEC3 *)&self->pos, &offset);
    ScaleTo(&tail, (VEC3 *)&self->forward, -(state->trailLength + 1.0f));
    Add(&tail, &tail, (VEC3 *)&self->pos);
    Add(&p6, &tail, &offset);
    Sub(&p7, &tail, &offset);
    Lerp(&p2, &p0, &p6, 0.3f);
    Lerp(&p3, &p1, &p7, 0.3f);
    Lerp(&p4, &p0, &p6, 0.7f);
    Lerp(&p5, &p1, &p7, 0.7f);
    u0 = scroll + 0.0f;
    v0 = 0.0f;
    u1 = scroll + 1.0f;
    v1 = 1.0f;
    headColor = D_L03_002D6638[state->kind].trailHeadColor;
    tailColor = D_L03_002D6638[state->kind].trailTailColor;
    PUT_VERTEX(&verts[0], u0, v0, headColor, p0);
    PUT_VERTEX(&verts[1], u0, v0, headColor, p0);
    PUT_VERTEX(&verts[2], u0, v1, headColor, p1);
    PUT_VERTEX(&verts[3], u1, v0, headColor, p2);
    PUT_VERTEX(&verts[4], u1, v1, headColor, p3);
    PUT_VERTEX(&verts[5], u0, v0, headColor, p2);
    PUT_VERTEX(&verts[6], u0, v1, headColor, p3);
    PUT_VERTEX(&verts[7], u1, v0, headColor, p4);
    PUT_VERTEX(&verts[8], u1, v1, headColor, p5);
    PUT_VERTEX(&verts[9], u0, v0, headColor, p4);
    PUT_VERTEX(&verts[10], u0, v1, headColor, p5);
    PUT_VERTEX(&verts[11], u1, v0, tailColor, p6);
    PUT_VERTEX(&verts[12], u1, v1, tailColor, p7);
    PUT_VERTEX(&verts[13], u1, v1, tailColor, p7);
    state->trailScroll += 0.2f;
    if (state->trailScroll < 0.0f) {
        state->trailScroll += 1.0f;
    } else if (state->trailScroll > 1.0f) {
        state->trailScroll -= 1.0f;
    }
    verts += 14;
    DRAW_PushMesh__FiUii(14, g_BlasterShot_trail_mat, 0);

    SetLength(&offset, &side, D_L03_002D6638[state->kind].coreWidth);
    Add(&p0, (VEC3 *)&self->pos, &offset);
    Sub(&p1, (VEC3 *)&self->pos, &offset);
    SetLength(&tail, (VEC3 *)&self->forward, -state->trailLength);
    Add(&tail, &tail, (VEC3 *)&self->pos);
    Add(&p2, &tail, &offset);
    Sub(&p3, &tail, &offset);
    headColor = D_L03_002D6638[state->kind].coreHeadColor;
    tailColor = D_L03_002D6638[state->kind].coreTailColor;
    PUT_VERTEX(&verts[0], u0, 0.0f, headColor, p0);
    PUT_VERTEX(&verts[1], u0, 0.0f, headColor, p0);
    PUT_VERTEX(&verts[2], u0, 1.0f, headColor, p1);
    PUT_VERTEX(&verts[3], u1, 0.0f, tailColor, p2);
    PUT_VERTEX(&verts[4], u1, 1.0f, tailColor, p3);
    PUT_VERTEX(&verts[5], u1, 1.0f, tailColor, p3);
    DRAW_PushMesh__FiUii(6, g_BlasterShot_trail_mat2, 0);
    state->trailLength += 2.0f;
}
