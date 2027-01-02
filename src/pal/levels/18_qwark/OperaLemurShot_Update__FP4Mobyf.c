/* OperaLemurShot_Update__FP4Mobyf -- 668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a lemur's shot along its falling path, and explodes it on the world, on
 * the player or below the stage; a spent shot is destroyed after one second.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyCollPrim MobyCollPrim;
typedef struct CollisionMesh CollisionMesh;
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct MobyCollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyCollPrims *prims;     /* 0x10 */
    const CollisionMesh *mesh;      /* 0x14 */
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
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct LemurShotState {
    VEC3 velocity;                  /* 0x00 */
    VEC3 spinAxis;                  /* 0x0C */
    Moby *shooter;                  /* 0x18 */
} LemurShotState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                   const MATRIX3 *rotation);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *point, CollSurfaceInfo *surface, const VEC3 *pos, float radius, int mask, int a, int b,
    unsigned int c, int d);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int attacker, unsigned int weapon,
                                                        VEC3 *direction, VEC3 *pos, Moby *source);
extern void OperaLemurShot_Explode__FP4Moby(Moby *self);
extern void OperaLemurShot_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const DRAW_RenderContext *, void *), void *data, unsigned int flags);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0)
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, &moby->matrix);
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh,
                                                                        &moby->matrix);
}

/* Damages what the shot ran into and explodes the shot. */
static __inline__ void HitMoby(Moby *self, Moby *target)
{
    ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(target, 0xE83752F5, 0xE83752F5, (VEC3 *)&self->matrix.row[2],
                                                (VEC3 *)&self->matrix.row[3], self);
    OperaLemurShot_Explode__FP4Moby(self);
}

void OperaLemurShot_Update__FP4Mobyf(Moby *self, float dt)
{
    LemurShotState *state = self->state;
    MATRIX3 rotation;
    VEC3 point;
    CollSurfaceInfo surface;
    unsigned char clear;

    if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    Add((VEC3 *)&self->matrix.row[3], (VEC3 *)&self->matrix.row[3], &state->velocity);
    state->velocity.y += -(3.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->spinAxis, -0.5f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);

    clear = NearlyEqual(MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
                         &point, &surface, (VEC3 *)&self->matrix.row[3], 1.0f, 0x28, 0, 0, 0, 1),
                     1.0f);
    if (!clear) {
        if (surface.kind == 2) {
            if (surface.moby != state->shooter)
                HitMoby(self, surface.moby);
        } else {
            OperaLemurShot_Explode__FP4Moby(self);
        }
    } else if (TestSphereWithMoby((VEC3 *)&self->matrix.row[3], 1.0f, g_pActivePlayer->moby)) {
        HitMoby(self, g_pActivePlayer->moby);
    } else {
        if (self->matrix.row[3].y <= -8.0f)
            OperaLemurShot_Explode__FP4Moby(self);
        self->timer += 1.0f / (0.5f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            OperaLemurShot_Draw__FPC18DRAW_RenderContextPv, self, 0);
    }
}
