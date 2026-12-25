/* BackgroundPerson_Create__FPC4VEC3fUiUiffiUi -- 912 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a background person of the given form: places it, gives it an instance of
 * the form's model, starts the given animation and adds it to the collision grid.
 * The new grid link is empty when it is taken out of its list, so only its first field
 * is cleared there. The fourth components of the matrix rows copied to the instance are never set.
 * The result of starting the animation is not used.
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

typedef struct BackgroundPersonModel {
    LWMODEL_File model;                     /* 0x00 */
    char pad_14[0xC];
    LWANIM_Table table;                     /* 0x20 */
    LWANIM_State states[6];                 /* 0x28 */
    const void *damage;                     /* 0xD0 */
} BackgroundPersonModel;

typedef struct BackgroundPersonConfig {
    int variantMin;                         /* 0x00 */
    int variantMax;                         /* 0x04 */
} BackgroundPersonConfig;

typedef struct BackgroundPersonTroupe {
    char pad_00[0x1C];
    BackgroundPersonModel *models;  /* 0x1C */
    int numModels;                          /* 0x20 */
    int unk_24;
    const BackgroundPersonConfig *config;   /* 0x28 */
} BackgroundPersonTroupe;

typedef struct MobyType MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const void *owner;                          /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct BackgroundPersonActor {
    MATRIX4 matrix;                         /* 0x00 */
    const MobyType *type;                   /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char state;                    /* 0x45 */
    unsigned char group;                    /* 0x46 */
    unsigned char anim;                     /* 0x47 */
    float height;                           /* 0x48 */
    float radius;                           /* 0x4C */
    int variant;                            /* 0x50 */
    int field_54;                           /* 0x54 */
    unsigned int flags;                     /* 0x58 */
    int unk_5C;
    LWANIM_Context context;                 /* 0x60 */
    ApeAnimCompositor *compositor;          /* 0x68 */
    char pad_6C[0x48];
    WorldGridTransientLink link;            /* 0xB4 */
    ApeInstance *instance;                  /* 0xCC */
} BackgroundPersonActor;

extern BackgroundPersonTroupe D_L10_003B6730;
extern const MobyType D_L10_0026EC30;
extern WorldGrid G_dynaGrid[];
extern BackgroundPersonActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, void *troupe, int wanted);
extern void MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff(MATRIX4 *out, int op, const MATRIX4 *matrix, float x, float y, float z);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const void *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int rand(void);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int index);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void SetVisible__6ApeObjbT1(ApeInstance *self, int visible, int recurse);
extern ApeAnimCompositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeInstance *instance, unsigned int count);
extern int LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(ApeAnimCompositor *compositor, LWANIM_Table *table, LWANIM_Context *context, LWANIM_State *state, float a, float b, float blend);
extern void Evaluate__17ApeAnimCompositorfb(ApeAnimCompositor *self, int flag, float time);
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

static __inline__ void GetMatrix(AMtx *mtx, const MATRIX4 *matrix)
{
    AMtx m;

    SetVec(Row(&m, 0), (const VEC3 *)&matrix->row[0]);
    SetVec(Row(&m, 1), (const VEC3 *)&matrix->row[1]);
    SetVec(Row(&m, 2), (const VEC3 *)&matrix->row[2]);
    SetVec(Row(&m, 3), (const VEC3 *)&matrix->row[3]);
    CopyMatrix(mtx, &m);
}

static __inline__ void InitLink(WorldGridTransientLink *link, const void *owner, int kind)
{
    link->owner = owner;
    link->kind = kind;
    link->previous = 0;
}

/* Boxes wider than eight units go to the coarse grid. */
static __inline__ int PickGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddBounds(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes)
{
    int grid = PickGrid(min, max);

    AddToGrid(link, min, max, attributes, grid);
}

/* Takes a link out of the list it is in. */
static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
    link->next = 0;
}

/* Enters a link into the grid that fits the bounds of its owner. */
static __inline__ void AddLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    Unlink(link);
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddBounds(link, &min, &max, attributes);
    }
}

void BackgroundPerson_Create__FPC4VEC3fUiUiffiUi(const VEC3 *position, float angle, unsigned int form, unsigned int anim, float height, float radius, int group, unsigned int flags)
{
    BackgroundPersonTroupe *troupe = &D_L10_003B6730;
    BackgroundPersonModel *model = &troupe->models[form];

    if (model->model.instance != 0) {
        MATRIX4 rotation;
        int count;
        BackgroundPersonActor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

        if (count != 0) {
            float scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&model->model, 0);
            LWANIM_State *state;
            AMtx mtx;

            VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, angle);
            MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff(&actor->matrix, 0, &rotation, scale, scale, scale);
            VEC_Copy((VEC3 *)&actor->matrix.row[3], position);
            state = &model->states[anim];
            actor->form = form;
            actor->type = &D_L10_0026EC30;
            actor->state = 0;
            actor->instance = Clone(model->model.instance, 5);
            SetVisible__6ApeObjbT1(model->model.instance, 0, 0);
            actor->compositor = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(actor->instance, 1);
            SetVisible__6ApeObjbT1(actor->instance, 1, 0);
            actor->group = group;
            actor->anim = anim;
            actor->height = height;
            actor->radius = radius;
            actor->variant = RandomInt(troupe->config->variantMin, troupe->config->variantMax);
            actor->field_54 = 0;
            actor->flags = flags;
            LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(actor->compositor, &model->table, &actor->context, state, 0.0f, height, 0.15f);
            Evaluate__17ApeAnimCompositorfb(actor->compositor, 1, 0.0f);
            GetMatrix(&mtx, &actor->matrix);
            SetMatrix(actor->instance, &mtx);
            InitLink(&actor->link, actor, 2);
            AddLink(&actor->link, 0x1591);
        }
    }
}
