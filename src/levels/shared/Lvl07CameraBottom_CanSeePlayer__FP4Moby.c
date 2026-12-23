/* Lvl07CameraBottom_CanSeePlayer__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the camera's flashlight finds the player. The camera's own model is
 * taken out of the collision for the test.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

/* The animated model of a moby, with its collision switches. */
typedef struct Model {
    int unk_00;                             /* 0x00 */
    const VMethod *vtbl;                    /* 0x04 */
} Model;

typedef struct TypeInfo {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} TypeInfo;

typedef struct MobyType {
    char pad_00[0x10];
    TypeInfo *info;                         /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
} Moby;

typedef struct State {
    char pad_00[8];
    Moby *light;                            /* 0x08 */
    struct Flashlight *flashlight;          /* 0x0C */
    VEC3 lightPos;                          /* 0x10 */
} State;

typedef struct PLAYER {
    char pad_00[0x268];
    int flags;                              /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;

extern int HideObject_IsActive__Fv(void);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(
    struct Flashlight *flashlight, const VEC3 *pos, const VEC3 *head, const VEC3 *feet, int a);

static __inline__ Model *GetModel(Moby *moby)
{
    Model *model = 0;

    if (moby->type->info->flags & 0x4000) {
        model = (Model *)moby->state;
    }
    return model;
}

static __inline__ void SetCollision(Model *model, int mask, int bits)
{
    model->vtbl[2].func((char *)model + model->vtbl[2].delta, mask, bits);
}

int Lvl07CameraBottom_CanSeePlayer__FP4Moby(Moby *self)
{
    State *state;
    VEC3 head;
    VEC3 target;
    Model *model;
    int seen;

    if (((g_pActivePlayer->flags >> 1) & 1) && G_levelId == 1 && HideObject_IsActive__Fv()) {
        return 0;
    }
    state = (State *)self->state;
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    head.x = target.x;
    head.y = target.y + 0.6f;
    head.z = target.z;
    model = GetModel(state->light);
    SetCollision(model, -1, 8);
    seen = 0;
    if (state->flashlight != 0) {
        seen = Flashlight_Detect__FP10FlashlightPC4VEC3N21b(state->flashlight, &state->lightPos, &head, &target, 0);
    }
    SetCollision(model, ~8, 0);
    return seen;
}
