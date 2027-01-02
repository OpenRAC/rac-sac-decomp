/* PirateCannonShot_Update__FP4Mobyf -- 596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a cannon ball along its falling, spinning path and detonates it when it
 * hits the world, another moby or the player.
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

typedef struct CollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    void *prims;                    /* 0x04 */
} CollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollPrims *prims;               /* 0x10 */
    void *mesh;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CannonShotState {
    char pad_00[8];
    Moby *owner;                    /* 0x08 */
    VEC3 velocity;                  /* 0x0C */
} CannonShotState;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern PLAYER *g_pActivePlayer;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input,
                                                                    const MATRIX3 *rotation);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, CollSurfaceInfo *info, const VEC3 *pos, float radius, int a, int b, int c,
    unsigned int d, int e);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const void *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const void *mesh, const MATRIX4 *matrix);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int enemy,
                                                          unsigned int attack, VEC3 *direction,
                                                          VEC3 *position, Moby *source);
extern void PirateCannonShot_Detonate__FP4Moby(Moby *self);
extern void PirateCannonShot_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context,
                                                              void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const DRAW_RenderContext *, void *), void *data, unsigned int flags);

static __inline__ void AddVec(VEC3 *a, const VEC3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static __inline__ int IsNear(float a, float b, float epsilon)
{
    int near = __builtin_fabsf(a - b) <= epsilon;

    return (unsigned char)near;
}

/* Tests a sphere against the collision primitives of a moby, or its mesh when it has none. */
static __inline__ int TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned char hit;

    if (form->prims != 0)
        hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, (const MATRIX4 *)moby);
    else
        hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
            pos, radius, form->mesh, (const MATRIX4 *)moby);
    return hit;
}

void PirateCannonShot_Update__FP4Mobyf(Moby *self, float dt)
{
    CannonShotState *state = self->state;
    MATRIX3 spin;
    VEC3 hit;
    CollSurfaceInfo info;

    state->velocity.y += -(9.8f * (1.0f / 25.0f) * (1.0f / 25.0f));
    AddVec(&self->pos, &state->velocity);
    self->timer += 1.0f / 25.0f;
    if (self->timer >= 5.0f)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&spin, &self->up, 0.25f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3((MATRIX4 *)self, (MATRIX4 *)self, &spin);

    if (!IsNear(MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
                    &hit, &info, &self->pos, 1.0f, 0x28, 0, 0, 0, 1),
                1.0f, 0.00001f)) {
        if (info.kind == 2) {
            if (info.moby == state->owner)
                return;
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, 0x52E9E478, 0x972BED7D, &self->up,
                                                          &self->pos, self);
        }
        PirateCannonShot_Detonate__FP4Moby(self);
    }

    if (TestSphereWithMoby(&self->pos, 1.0f, g_pActivePlayer->moby)) {
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, 0x52E9E478, 0x972BED7D,
                                                      &self->up, &self->pos, self);
        PirateCannonShot_Detonate__FP4Moby(self);
    }
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
        PirateCannonShot_Draw__FPC18DRAW_RenderContextPv, self, 0);
}
