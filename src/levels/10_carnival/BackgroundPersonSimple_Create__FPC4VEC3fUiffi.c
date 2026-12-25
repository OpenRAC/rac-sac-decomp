/* BackgroundPersonSimple_Create__FPC4VEC3fUiffi -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a simple background person of the given form: places it, picks a random
 * variant, gives it an instance of the form's model and starts its first animation.
 * The fourth components of the matrix rows copied to the instance are never set.
 * The matrix goes to the instance through two local copies, one after the other.
 * The results of the blend call and of the evaluation are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                            /* 0x00 */
} MATRIX43;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    VEC3 v;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                           /* 0x00 */
} AMtx;

typedef struct ApeInstance ApeInstance;

typedef struct ApeInstanceVtbl {
    char pad_00[0x50];
    short cloneDelta;                       /* 0x50 */
    short cloneIndex;
    ApeInstance *(*clone)(void *self, int flags);   /* 0x54 */
} ApeInstanceVtbl;

struct ApeInstance {
    char pad_00[0xC];
    const ApeInstanceVtbl *vtbl;            /* 0x0C */
    AMtx mtx;                               /* 0x10 */
};

typedef struct ApeAnimCompositor ApeAnimCompositor;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeInstance *instance;                  /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_Table {
    char pad_00[8];
} LWANIM_Table;

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_Context {
    char pad_00[8];
} LWANIM_Context;

typedef struct BackgroundPersonSimpleModel {
    LWMODEL_File model;                     /* 0x00 */
    char pad_14[0xC];
    LWANIM_Table table;                     /* 0x20 */
    LWANIM_State states[2];                 /* 0x28 */
} BackgroundPersonSimpleModel;

typedef struct BackgroundPersonSimpleConfig {
    int variantMin;                         /* 0x00 */
    int variantMax;                         /* 0x04 */
} BackgroundPersonSimpleConfig;

typedef struct BackgroundPersonSimpleTroupe {
    char pad_00[0x1C];
    BackgroundPersonSimpleModel *models;  /* 0x1C */
    int numModels;                          /* 0x20 */
    int unk_24;
    const BackgroundPersonSimpleConfig *config;   /* 0x28 */
} BackgroundPersonSimpleTroupe;

typedef struct BackgroundPersonSimpleActor {
    MATRIX43 matrix;                        /* 0x00 */
    unsigned char form;                     /* 0x30 */
    unsigned char state;                    /* 0x31 */
    unsigned char group;                    /* 0x32 */
    int variant;                            /* 0x34 */
    float height;                           /* 0x38 */
    float radius;                           /* 0x3C */
    int unk_40;
    LWANIM_Context context;                 /* 0x44 */
    ApeAnimCompositor *compositor;          /* 0x4C */
    char pad_50[0x48];
    ApeInstance *instance;                  /* 0x98 */
} BackgroundPersonSimpleActor;

extern BackgroundPersonSimpleTroupe D_L10_003B6768;
extern BackgroundPersonSimpleActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, void *troupe, int wanted);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC7MATRIX4fff(MATRIX43 *out, int op, const MATRIX4 *matrix, float x, float y, float z);
extern int rand(void);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int index);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void SetVisible__6ApeObjbT1(ApeInstance *self, int visible, int recurse);
extern ApeAnimCompositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeInstance *instance, unsigned int count);
extern int LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(ApeAnimCompositor *compositor, LWANIM_Table *table, LWANIM_Context *context, LWANIM_State *state, float a, float b, float blend);
extern float Evaluate__17ApeAnimCompositorfb(ApeAnimCompositor *self, int flag, float time);
extern void Dirty__6ApeObj(ApeInstance *self);

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

/* Random whole number from low up to, but without, high. */
static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ ApeInstance *Clone(ApeInstance *self, int flags)
{
    return self->vtbl->clone((char *)self + self->vtbl->cloneDelta, flags);
}

static __inline__ AVec3 *Row(AMtx *mtx, int index)
{
    return &mtx->row[index];
}

static __inline__ void SetVec(AVec3 *dst, const VEC3 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->v.x = x;
    dst->v.y = y;
    dst->v.z = z;
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0].q;
    u128 row1 = src->row[1].q;
    u128 row2 = src->row[2].q;
    u128 row3 = src->row[3].q;

    dst->row[0].q = row0;
    dst->row[1].q = row1;
    dst->row[2].q = row2;
    dst->row[3].q = row3;
}

static __inline__ void SetMatrix(ApeInstance *self, const AMtx *mtx)
{
    CopyMatrix(&self->mtx, mtx);
    Dirty__6ApeObj(self);
}

/* Gives the matrix of a person to its render instance. */
static __inline__ void SyncInstance(BackgroundPersonSimpleActor *actor)
{
    AMtx mtx;
    AMtx m;

    SetVec(Row(&m, 0), &actor->matrix.row[0]);
    SetVec(Row(&m, 1), &actor->matrix.row[1]);
    SetVec(Row(&m, 2), &actor->matrix.row[2]);
    SetVec(Row(&m, 3), &actor->matrix.row[3]);
    CopyMatrix(&mtx, &m);
    SetMatrix(actor->instance, &mtx);
}

void BackgroundPersonSimple_Create__FPC4VEC3fUiffi(const VEC3 *position, float angle, unsigned int form, float height, float radius, int group)
{
    BackgroundPersonSimpleTroupe *troupe = &D_L10_003B6768;
    BackgroundPersonSimpleModel *model = &troupe->models[form];

    if (model->model.instance != 0) {
        MATRIX4 rotation;
        int count;
        BackgroundPersonSimpleActor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

        if (count != 0) {
            float scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&model->model, 0);
            LWANIM_State *state = &model->states[0];

            VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, angle);
            MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC7MATRIX4fff(&actor->matrix, 0, &rotation, scale, scale, scale);
            VEC_Copy(&actor->matrix.row[3], position);
            actor->form = form;
            actor->group = group;
            actor->state = 0;
            actor->height = height;
            actor->radius = radius;
            actor->variant = RandomInt(troupe->config->variantMin, troupe->config->variantMax);
            actor->instance = Clone(model->model.instance, 5);
            SetVisible__6ApeObjbT1(model->model.instance, 0, 0);
            actor->compositor = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(actor->instance, 1);
            SetVisible__6ApeObjbT1(actor->instance, 1, 0);
            LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(actor->compositor, &model->table, &actor->context, state, 0.0f, height, 0.15f);
            Evaluate__17ApeAnimCompositorfb(actor->compositor, 1, 0.0f);
            SyncInstance(actor);
        }
    }
}
