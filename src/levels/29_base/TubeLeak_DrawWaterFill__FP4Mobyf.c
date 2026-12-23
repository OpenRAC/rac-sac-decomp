/* TubeLeak_DrawWaterFill__FP4Mobyf -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the rising water in front of the camera as one translucent strip of
 * six vertices: its lower edge is fixed and its upper edge climbs with time.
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

typedef struct Moby Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern Basis g_cam_worldMat;
extern Basis g_identityMatrix;
extern const VEC3 G_UpVector;
extern unsigned int D_L29_0027F89C;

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

static __inline__ void Lower(Vec3A *d, const VEC3 *up)
{
    d->x -= up->x;
    d->y -= up->y;
    d->z -= up->z;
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

void TubeLeak_DrawWaterFill__FP4Mobyf(Moby *self, float time)
{
    if (DRAW_GetVertexBufferSpace__Fv() >= 6 * sizeof(WaterVertex)) {
        Basis *cam;
        WaterVertex *vtx;
        Vec3A p0;
        Vec3A p1;
        Vec3A p2;
        Vec3A p3;

        if (CamBasis() != 0) {
            cam = CamBasis();
        } else {
            cam = &g_identityMatrix;
        }
        vtx = DRAW_GetVertexBuffer__Fv();
        AddScaled(&p0, &cam->pos, &cam->right, 5.0f);
        AddScaled(&p1, &cam->pos, &cam->right, 5.0f);
        SubScaled(&p2, &cam->pos, &cam->right, 5.0f);
        SubScaled(&p3, &cam->pos, &cam->right, 5.0f);
        Raise(&p0, &G_UpVector, time - 0.5f);
        Lower(&p1, &G_UpVector);
        Raise(&p2, &G_UpVector, time - 0.5f);
        Lower(&p3, &G_UpVector);
        AddScaled(&p0, &p0, &cam->forward, 2.1f);
        AddScaled(&p1, &p1, &cam->forward, 2.1f);
        AddScaled(&p2, &p2, &cam->forward, 2.1f);
        AddScaled(&p3, &p3, &cam->forward, 2.1f);
        PUT_VERTEX(&vtx[0], 0.0f, 0.0f, p0);
        PUT_VERTEX(&vtx[1], 0.0f, 0.0f, p0);
        PUT_VERTEX(&vtx[2], 0.0f, 1.0f, p1);
        PUT_VERTEX(&vtx[3], 1.0f, 0.0f, p2);
        PUT_VERTEX(&vtx[4], 1.0f, 1.0f, p3);
        PUT_VERTEX(&vtx[5], 1.0f, 1.0f, p3);
        DRAW_PushMesh__FiUii(6, D_L29_0027F89C, 0);
    }
}
