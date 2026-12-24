/* TubeLeak_DrawWaterTop__FP4Mobyf -- 1544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the surface of the rising water as one translucent strip of six
 * vertices, from just in front of the camera to fifteen units ahead of it,
 * at a height that climbs with time.
 *
 * The volume's matrix is split into a rotation and a scale that are never read, the
 * scale is cleared before it is filled and copied twice, the camera flag is tested
 * twice, and the height of the forward vector is copied before it is cleared; the
 * retail code does the same.
 *
 * Adapted from rac-sac-decomp src/levels/29_base/TubeLeak_DrawWaterFill__FP4Mobyf.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Vec3A { float x, y, z; } __attribute__((aligned(16))) Vec3A;

typedef struct Basis {
    Vec3A right;                /* 0x00 */
    Vec3A up;                   /* 0x10 */
    Vec3A forward;              /* 0x20 */
    Vec3A pos;                  /* 0x30 */
} Basis;

typedef struct WaterVertex {
    float u, v;                 /* 0x00 */
    unsigned int color;         /* 0x08 */
    float x, y, z;              /* 0x0C */
} WaterVertex;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Matrix4 {
    VEC4 row[4];
} Matrix4;

typedef struct Matrix3 {
    VEC3 row[3];
} Matrix3;

typedef struct WaterVolume {
    int unk_00;
    Matrix4 matrix;             /* 0x04 */
} WaterVolume;

typedef struct TubeLeakParams {
    char pad_00[0x14];
    WaterVolume *volume;        /* 0x14 */
} TubeLeakParams;

typedef struct Moby {
    char pad_00[0x54];
    TubeLeakParams *params;     /* 0x54 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern Basis g_cam_worldMat;
extern Basis g_identityMatrix;
extern const VEC3 G_UpVector;
extern unsigned int D_L29_0027F8A0;

extern float sqrtf(float x);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern WaterVertex *DRAW_GetVertexBuffer__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

static __inline__ Basis *CamBasis(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void AddScaled(Vec3A *d, const Vec3A *a, const Vec3A *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void SubScaled(Vec3A *d, const Vec3A *a, const Vec3A *b, float k)
{
    d->x = a->x - b->x * k;
    d->y = a->y - b->y * k;
    d->z = a->z - b->z * k;
}

static __inline__ void Raise(Vec3A *d, const VEC3 *up, float k)
{
    d->x += up->x * k;
    d->y += up->y * k;
    d->z += up->z * k;
}

static __inline__ void Copy(Vec3A *d, const Vec3A *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ float Length(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

static __inline__ void Scale(Vec3A *d, const Vec3A *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Normalize(Vec3A *d, const Vec3A *a)
{
    float length = Length(a->x, a->y, a->z);

    Scale(d, a, 1.0f / length);
}

static __inline__ void SetScaled(VEC3 *d, float k, float x, float y, float z)
{
    d->x = k * x;
    d->y = k * y;
    d->z = k * z;
}

/* Splits a matrix into its rotation and the returned scale. */
static __inline__ VEC3 SplitScale(Matrix3 *rotation, const Matrix4 *m)
{
    VEC3 scale = {0.0f, 0.0f, 0.0f};

    scale.x = Length(m->row[0].x, m->row[0].y, m->row[0].z);
    SetScaled(&rotation->row[0], 1.0f / scale.x, m->row[0].x, m->row[0].y, m->row[0].z);
    scale.y = Length(m->row[1].x, m->row[1].y, m->row[1].z);
    SetScaled(&rotation->row[1], 1.0f / scale.y, m->row[1].x, m->row[1].y, m->row[1].z);
    scale.z = Length(m->row[2].x, m->row[2].y, m->row[2].z);
    SetScaled(&rotation->row[2], 1.0f / scale.z, m->row[2].x, m->row[2].y, m->row[2].z);
    return scale;
}

static __inline__ void SetVector(VEC3 *d, VEC3 value)
{
    *d = value;
}

#define PUT_VERTEX(vtx, tu, tv, p) \
    do { \
        WaterVertex *out = (vtx); \
        out->u = (tu); \
        out->v = (tv); \
        out->color = 0x77CC4444; \
        out->x = (p).x; \
        out->y = (p).y; \
        out->z = (p).z; \
    } while (0)

void TubeLeak_DrawWaterTop__FP4Mobyf(Moby *self, float time)
{
    TubeLeakParams *params = self->params;

    if (DRAW_GetVertexBufferSpace__Fv() >= 6 * sizeof(WaterVertex)) {
        Matrix4 matrix = params->volume->matrix;
        WaterVertex *vtx = DRAW_GetVertexBuffer__Fv();
        Basis *cam;
        Matrix3 rotation;
        VEC3 scale;

        if (CamBasis() != 0) {
            cam = CamBasis();
        } else {
            cam = &g_identityMatrix;
        }
        SetVector(&scale, SplitScale(&rotation, &matrix));
        {
            Vec3A p0;
            Vec3A p1;
            Vec3A p2;
            Vec3A p3;
            Vec3A ahead;

            AddScaled(&p0, &cam->pos, &cam->right, 5.0f);
            SubScaled(&p2, &cam->pos, &cam->right, 5.0f);
            Raise(&p0, &G_UpVector, time - 0.5f);
            Raise(&p2, &G_UpVector, time - 0.5f);
            AddScaled(&p0, &p0, &cam->forward, 2.1f);
            AddScaled(&p2, &p2, &cam->forward, 2.1f);
            Copy(&ahead, &cam->forward);
            ahead.y = 0.0f;
            Normalize(&ahead, &ahead);
            AddScaled(&p1, &p0, &ahead, 15.0f);
            AddScaled(&p3, &p2, &ahead, 15.0f);
            PUT_VERTEX(&vtx[0], 0.0f, 0.0f, p0);
            PUT_VERTEX(&vtx[1], 0.0f, 0.0f, p0);
            PUT_VERTEX(&vtx[2], 0.0f, 1.0f, p1);
            PUT_VERTEX(&vtx[3], 1.0f, 0.0f, p2);
            PUT_VERTEX(&vtx[4], 1.0f, 1.0f, p3);
            PUT_VERTEX(&vtx[5], 1.0f, 1.0f, p3);
            DRAW_PushMesh__FiUii(6, D_L29_0027F8A0, 0);
        }
    }
}
