/* CameraFadeObject_Update__FP4Mobyf -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades the object out while it stands between the camera and the point the
 * enemies aim at on the player, and back in when the view is free again.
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

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long unk_A0_0 : 41;  /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long unk_A0_49 : 15;
} ApeObj;

typedef struct FadeState {
    char pad_00[8];
    float opacity;                  /* 0x08 */
} FadeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[7];
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    FadeState *state;               /* 0x58 */
    char pad_5C[8];
    union {
        int all;
        struct {
            unsigned int unk_0 : 5;
            unsigned int hidden : 1;
            unsigned int faded : 1;
            unsigned int unk_7 : 25;
        } bit;
    } flags;                        /* 0x64 */
    unsigned int tint;              /* 0x68 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int enemyTarget;       /* 0x2A4 */
} PLAYER;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4(const VEC3 *start, const VEC3 *dir, float length, const CollisionMesh *mesh, const MATRIX4 *matrix);
extern int MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), unsigned int stage);
extern void CameraFadeObject_RenderAlpha__FP4Moby(Moby *self);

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

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ float Clamp(const float *v, float lo, float hi)
{
    return *ClampRef(v, &lo, &hi);
}

void CameraFadeObject_Update__FP4Mobyf(Moby *self, float dt)
{
    MobyColl *collision = self->type->forms[self->form].collision;
    MobyCollPrim *prims = collision ? collision->prims : 0;
    int primCount = prims ? collision->primCount : 0;
    CollisionMesh *mesh = self->type->forms[self->form].mesh;
    const MATRIX4 *camera = GetCameraMatrix();
    FadeState *state = self->state;
    int visible = 1;

    if (camera) {
        VEC3 dir;
        VEC3 target;
        float length;

        ENEMYTARGET_GetAimPos__FUiP4VEC3(g_pActivePlayer->enemyTarget, &target);
        Sub(&dir, &target, (const VEC3 *)&camera->pos);
        length = Normalize(&dir);
        if (prims && MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4((const VEC3 *)&camera->pos, &dir, length, prims, primCount, &self->matrix)) {
            visible = 0;
        } else if (mesh && COL_TestRayWithMesh__FPC4VEC3T0fPC13CollisionMeshPC7MATRIX4((const VEC3 *)&camera->pos, &dir, length, mesh, &self->matrix)) {
            visible = 0;
        }
        if (visible) {
            state->opacity += 2.0f;
        } else {
            state->opacity += -1.0f;
        }
        state->opacity = Clamp(&state->opacity, 0.1f, 1.0f);
        if (self->object) {
            self->object->alpha = (int)(state->opacity * 255.0f);
        }
        self->flags.bit.faded = state->opacity != 1.0f;
        self->tint = ((int)(state->opacity * 255.0f) << 24) | 0xFFFFFF;
        if (self->flags.all & 0x40) {
            MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, CameraFadeObject_RenderAlpha__FP4Moby, 4);
        }
        self->flags.bit.hidden = self->flags.bit.faded;
    }
}
