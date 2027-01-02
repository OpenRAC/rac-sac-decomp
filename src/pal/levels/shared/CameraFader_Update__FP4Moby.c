/* CameraFader_Update__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades the object out while it stands between the camera and the camera's
 * target, and back in when the view is free again.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyCollPrim MobyCollPrim;
typedef struct CollisionMesh CollisionMesh;

typedef struct MobyColl {
    unsigned char primCount;        /* 0x00 */
    char pad_01[3];
    MobyCollPrim *prims;            /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0xC];
    MobyColl *collision;            /* 0x0C */
    int unk_10;                     /* 0x10 */
    CollisionMesh *mesh;            /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x1F];
    unsigned int unk_64_0 : 5;      /* 0x64 */
    unsigned int hidden : 1;
    unsigned int faded : 1;
    unsigned int unk_64_7 : 25;
    union {
        unsigned int color;
        unsigned char channel[4];
    } tint;                         /* 0x68 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

extern float sqrtf(float x);
extern const VEC3 *CAMDRIVER_GetTargetPos__Fv(void);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4(const VEC3 *start, const VEC3 *dir, float length, const CollisionMesh *mesh, const MATRIX4 *matrix);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Scales the vector to unit length and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ const int *ClampRef(const int *v, const int *lo, const int *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

void CameraFader_Update__FP4Moby(Moby *self)
{
    MobyForm *form = &self->type->forms[self->form];
    MobyCollPrim *prims = form->collision ? form->collision->prims : 0;
    int primCount = prims ? form->collision->primCount : 0;
    CollisionMesh *mesh = form->mesh;
    const MATRIX4 *camera = GetCameraMatrix();
    int visible = 1;

    if (camera) {
        const VEC3 *target = CAMDRIVER_GetTargetPos__Fv();
        VEC3 dir;
        float length;
        int alpha;
        int low;
        int high;

        Sub(&dir, target, (const VEC3 *)&camera->pos);
        length = Normalize(&dir);
        if (prims && MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4((const VEC3 *)&camera->pos, &dir, length, prims, primCount, &self->matrix)) {
            visible = 0;
        } else if (mesh && COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4((const VEC3 *)&camera->pos, &dir, length, mesh, &self->matrix)) {
            visible = 0;
        }
        alpha = self->tint.channel[3];
        if (visible) {
            alpha += 20;
        } else {
            alpha -= 20;
        }
        low = 100;
        high = 255;
        alpha = *ClampRef(&alpha, &low, &high);
        self->faded = alpha != 255;
        self->tint.color = (alpha << 24) | 0xFFFFFF;
    }
}
