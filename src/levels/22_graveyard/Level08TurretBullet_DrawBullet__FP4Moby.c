/* Level08TurretBullet_DrawBullet__FP4Moby -- 1592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the turret's bullet as two flat streaks that widen behind the shot and
 * face the camera, each a strip of eight vertices fading out at the tail.
 *
 * The retail code tests twice whether the camera has been updated, once to choose
 * the matrix and once more to fetch it; both tests are kept.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                /* 0x00 */
} MATRIX4;

typedef struct StreakVertex {
    float u;                    /* 0x00 */
    float v;                    /* 0x04 */
    unsigned int color;         /* 0x08 */
    float x;                    /* 0x0C */
    float y;                    /* 0x10 */
    float z;                    /* 0x14 */
} StreakVertex;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;
extern int g_ParticleTextureHandles[];
extern unsigned int g_Level08TurretBullet_bullet_mat;
extern unsigned int g_Level08TurretBullet_bullet_mat2;

extern float sqrtf(float x);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern StreakVertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);

#define STREAK_VERTICES 8
#define BULLET_TEXTURE 76

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* out = v scaled to the given length */
static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float scale = length / Length(v);

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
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

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

#define PUT_VERTEX(ptr, tu, tv, tint, p) \
    do { \
        StreakVertex *vert = (ptr); \
        vert->u = (tu); \
        vert->v = (tv); \
        vert->color = (tint); \
        vert->x = (p).x; \
        vert->y = (p).y; \
        vert->z = (p).z; \
    } while (0)

/* One strip from the nose to the tail; the end vertices are doubled. */
#define PUT_STREAK(verts, front, back) \
    PUT_VERTEX(&(verts)[0], u0, v0, front, nose); \
    PUT_VERTEX(&(verts)[1], u0, v0, front, nose); \
    PUT_VERTEX(&(verts)[2], u0, v1, front, nearLeft); \
    PUT_VERTEX(&(verts)[3], u1, v0, front, nearRight); \
    PUT_VERTEX(&(verts)[4], u1, v1, front, farLeft); \
    PUT_VERTEX(&(verts)[5], u0, v0, back, farRight); \
    PUT_VERTEX(&(verts)[6], u0, v1, back, tail); \
    PUT_VERTEX(&(verts)[7], u1, v0, back, tail)

void Level08TurretBullet_DrawBullet__FP4Moby(Moby *self)
{
    StreakVertex *verts;
    MATRIX4 *camera;
    VEC3 side;
    VEC3 back;
    VEC3 nose;
    VEC3 nearLeft;
    VEC3 nearRight;
    VEC3 farLeft;
    VEC3 farRight;
    VEC3 tail;
    unsigned int frontColor;
    unsigned int backColor;
    float u0, v0, u1, v1;

    if (DRAW_GetVertexBufferSpace__Fv() < 2 * STREAK_VERTICES * sizeof(StreakVertex)) {
        return;
    }
    verts = DRAW_GetVertexBuffer__Fv();
    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    Cross(&side, (VEC3 *)&camera->row[2], (VEC3 *)&self->forward);
    if (LengthSquared(&side) < 1.0f / 1048576.0f) {
        Copy(&side, (VEC3 *)&self->up);
    }
    SetLength(&side, &side, 0.025f);
    SetLength(&back, (VEC3 *)&self->forward, -1.0f);

    Copy(&nose, (VEC3 *)&self->pos);
    AddScaled(&nearLeft, &nose, &back, 0.3f);
    Sub(&nearRight, &nearLeft, &side);
    Add(&nearLeft, &nearLeft, &side);
    AddScaled(&farLeft, &nose, &back, 0.7f);
    Sub(&farRight, &farLeft, &side);
    Add(&farLeft, &farLeft, &side);
    Add(&tail, (VEC3 *)&self->pos, &back);

    frontColor = 0xFF4080FF;
    backColor = 0x004080FF;
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    PUT_STREAK(verts, frontColor, backColor);
    g_Level08TurretBullet_bullet_mat = DRAW_SetMaterialTexHandle__FUii(
        g_Level08TurretBullet_bullet_mat, g_ParticleTextureHandles[BULLET_TEXTURE]);
    g_Level08TurretBullet_bullet_mat2 = DRAW_SetMaterialTexHandle__FUii(
        g_Level08TurretBullet_bullet_mat2, g_ParticleTextureHandles[BULLET_TEXTURE]);
    DRAW_PushMesh__FiUii(STREAK_VERTICES, g_Level08TurretBullet_bullet_mat, 0);
    frontColor = 0xFF80C0FF;
    backColor = 0x0080C0FF;
    verts += STREAK_VERTICES;
    PUT_STREAK(verts, frontColor, backColor);
    DRAW_PushMesh__FiUii(STREAK_VERTICES, g_Level08TurretBullet_bullet_mat2, 0);
}
