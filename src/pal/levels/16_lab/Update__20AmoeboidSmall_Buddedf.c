/* Update__20AmoeboidSmall_Buddedf -- 1296 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Holds the budding blob on its parent for a while, then throws it with gravity until
 * it lands. A landed blob joins the collision grid and becomes active when its place is
 * valid, buds again when it hit a moby and has buds left, and otherwise explodes.
 *
 * The height of the bud offset is computed and then replaced by a fixed value before
 * it is read; the original code performs both stores.
 */

#define MAX_BUDS 12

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

typedef struct Moby Moby;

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

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct BudSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} BudSlot;

typedef struct AmoeboidState {
    BudSlot buds[MAX_BUDS];         /* 0x000 */
} AmoeboidState;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct BuddedData {
    Moby *parent;                   /* 0x00 */
    VEC3 velocity;                  /* 0x04 */
    unsigned char endless;          /* 0x10 */
} BuddedData;

typedef struct StateMachine {
    char pad_00[0xC];
    BuddedData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SmallState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_20[0x1C];
    int slot;                       /* 0x03C */
    char pad_40[0x17];
    unsigned char active;           /* 0x057 */
    char pad_58[4];
    int holdFrames;                 /* 0x05C */
    int budsLeft;                   /* 0x060 */
    char pad_64[0x38];
    StateMachine machine;           /* 0x09C */
    State moveState;                /* 0x0B0 */
    char pad_B8[0x170];
    Moby *spawner;                  /* 0x228 */
} SmallState;

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char mode;             /* 0x31 */
    char pad_32[0xA];
    Moby *field_3C;                 /* 0x3C */
    Moby *parent;                   /* 0x40 */
    unsigned char flag_44;          /* 0x44 */
    unsigned char flag_45;          /* 0x45 */
    char pad_46[2];
    Moby *controller;               /* 0x48 */
    char pad_4C[8];
    unsigned int field_54;          /* 0x54 */
} Navigate;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern void *memset(void *dst, int value, unsigned int size);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *nav, const VEC4 *pos, int flag, float radius);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved,
    unsigned int flags);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit,
    CollSurfaceInfo *info, const VEC4 *from, const VEC4 *dir, float length, int a, int b,
    const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *hit,
    VEC3 *normal, CollSurfaceInfo *info, const VEC4 *center, float radius, int a, int b, Moby *ignore);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *spawner, const VEC3 *from,
    const VEC3 *to, Navigate *nav, Moby *parent, Moby *second, Moby *controller, int flagA, int flagB,
    unsigned int value, int endless);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop,
    float start);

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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddScaled(VEC4 *dst, const VEC3 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ void SubScaled(VEC3 *dst, const VEC4 *dir, float scale)
{
    dst->x -= dir->x * scale;
    dst->y -= dir->y * scale;
    dst->z -= dir->z * scale;
}

static __inline__ void Add(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void CopyPos(VEC3 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Update__20AmoeboidSmall_Buddedf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    BuddedData *data = self->machine->data;
    Navigate *nav = moby->params;
    SmallState *state = moby->state;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 4) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 3.5f, 0, 1);
            if (Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(nav, &moby->pos, 1, 0.75f)) {
                SetActiveState__12StateMachineP5State(&state->machine, &state->moveState);
                Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 4);
                InitTransient(&state->link, moby);
                AddTransient(&state->link, GetCollisionAttributes(moby) | 0x10);
                state->active = 1;
            } else {
                AmoeboidSmall_Explode__FP4Moby(moby);
            }
        }
    } else if (state->holdFrames != 0) {
        ((AmoeboidState *)nav->parent->state)->buds[state->slot].flags |= 4;
        state->holdFrames--;
    } else {
        CollSurfaceInfo info;
        VEC3 normal;
        float hit;

        ((AmoeboidState *)nav->parent->state)->buds[state->slot].flags &= ~4;
        if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info,
                &moby->pos, &moby->forward, 16.0f * (1.0f / 25.0f), 41, 1, data->parent, 0, 0)
            || MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(&hit, &normal,
                &info, &moby->pos, 0.3f, 41, 1, data->parent)) {
            if (!Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(nav, &moby->pos, 1, 0.75f))
                AmoeboidSmall_Explode__FP4Moby(moby);
            if (info.kind == 2 && (state->budsLeft != 0 || data->endless)) {
                VEC3 from;
                VEC3 to;
                VEC3 offset;
                Moby *bud;

                memset(&offset, 0, sizeof(offset));
                SubScaled(&offset, &moby->up, 0.25f);
                offset.y = 0.75f;
                CopyPos(&from, &moby->pos);
                Add(&from, &from, &offset);
                Add(&to, &from, &offset);
                bud = AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(state->spawner, &from, &to, nav,
                    nav->parent, nav->field_3C, nav->controller, nav->flag_44 != 0, nav->flag_45 != 0,
                    nav->field_54, data->endless);
                if (bud != 0)
                    AmoeboidSmall_AddController__FP4Moby(bud);
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                if (bud != 0)
                    ((SmallState *)bud->state)->budsLeft--;
                return;
            }
            if (info.kind == 2 || (nav->controller != 0 && nav->controller->mode != 0))
                AmoeboidSmall_Explode__FP4Moby(moby);
            nav->mode = 0;
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.4f, 0, 1);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
        } else {
            data->velocity.y += -(36.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
            AddScaled(&moby->pos, &data->velocity, 4.8f * (1.0f / 25.0f));
        }
    }
}
