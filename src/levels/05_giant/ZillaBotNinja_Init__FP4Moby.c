/* ZillaBotNinja_Init__FP4Moby -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a ninja of the giant robot fight: collision entry, navigation, enemy
 * controller, size, animation and the damage scale of the difficulty.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaShared_SpawnInWave__FP4Moby.c.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float animTime;                 /* 0x70 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct Navigate {
    char pad_00[0x10];
    int unk_10;                     /* 0x10 */
    char pad_14[4];
    int unk_18;                     /* 0x18 */
    char pad_1C[0x18];
} Navigate;

typedef struct NinjaState {
    float health;                   /* 0x00 */
    char pad_04[4];
    WorldGridTransientLink link;    /* 0x08 */
    Navigate navigate;              /* 0x20 */
    char pad_54[0x1C];
    float scale;                    /* 0x70 */
    float fullScale;                /* 0x74 */
    unsigned char controllerIndex;  /* 0x78 */
    unsigned char unk_79;           /* 0x79 */
    unsigned char unk_7A;           /* 0x7A */
    char pad_7B;
    int effects;                    /* 0x7C */
} NinjaState;

/* One tuning value of the ninjas. */
typedef struct NinjaSetting {
    int value;                      /* 0x00 */
} NinjaSetting;

extern NinjaSetting D_L05_00203864;
extern NinjaSetting D_L05_00203868;
extern Moby *D_L05_0020386C;
extern NinjaSetting D_L05_0020387C;
extern float D_L05_00203880;

extern void *memset(void *dst, int value, unsigned int size);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                       Moby *moby, int type,
                                                                       void *data);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius,
                                                      float height);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void ZillaBotNinja_PostAnimCallback__FP4Moby(Moby *moby);
extern int LEVEL_GetDifficulty__Fv(void);

static __inline__ void ScaleAxis(VEC4 *axis, float scale)
{
    axis->x *= scale;
    axis->y *= scale;
    axis->z *= scale;
}

int ZillaBotNinja_Init__FP4Moby(Moby *self)
{
    NinjaState *state = self->state;

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | D_L05_0020387C.value);

    memset(&state->navigate, 0, sizeof(Navigate));
    state->navigate.unk_10 = D_L05_00203864.value;
    state->navigate.unk_18 = D_L05_00203868.value;
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&state->navigate, self, 0, 0);
    state->controllerIndex = EnemyController_Add__FP4MobyT0P8Navigateff(
        D_L05_0020386C, self, &state->navigate, 2.0f, 2.0f);

    state->health = 3.0f;
    state->unk_79 = 0;
    state->unk_7A = 0;
    if (self->mode == 1)
        state->fullScale = state->scale = 5.0f;
    else
        state->fullScale = state->scale = 0.1f;
    ScaleAxis(&self->matrix.row[0], state->scale);
    ScaleAxis(&self->matrix.row[1], state->scale);
    ScaleAxis(&self->matrix.row[2], state->scale);

    self->animTime = 0.0f;
    self->flags |= 0x800000;
    MOBY_SnapMobyAnim__FP4MobyUif(self, 6, self->animTime);
    self->anim->postAnimCallback = ZillaBotNinja_PostAnimCallback__FP4Moby;
    state->effects = 0;
    D_L05_00203880 = LEVEL_GetDifficulty__Fv() * 0.05f + 1.0f;
    return 1;
}
