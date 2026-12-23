/* ArenaReaperBeast_KickoffMoby__FP4MobyN20Pv -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings a reaper beast into the arena: registers it with the enemy
 * controller, starts the entrance state of the current level, adds its
 * collision to the dynamic grid and enlarges the big variant. Destroys the
 * moby and returns 0 on a level that has no entrance for it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Navigate Navigate;
typedef struct Moby Moby;

typedef struct FormRecord {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[8];
    unsigned int hash;              /* 0x20 */
    char pad_24[0x10];
} FormRecord;

typedef struct MobyType {
    char pad_00[4];
    FormRecord *forms;              /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    int unk_00;
    State *active;                  /* 0x04 */
} StateMachine;

typedef struct ArenaMoveAndFight {
    State base;                     /* 0x00 */
} ArenaMoveAndFight;

typedef struct ArenaEnter {
    State base;                     /* 0x00 */
    char pad_0C[0x20];
} ArenaEnter;

typedef struct ArenaReaperBeastData {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    Moby *controller;               /* 0x020 */
    char pad_024[0x1C];
    unsigned int controllerSlot;    /* 0x040 */
    char pad_044[0x40];
    unsigned char active;           /* 0x084 */
    char pad_085[3];
    StateMachine machine;           /* 0x088 */
    char pad_090[0x150];
    ArenaMoveAndFight moveAndFight; /* 0x1E0 */
    char pad_1EC[0xF8];
    ArenaEnter enterPrison;         /* 0x2E4 */
    ArenaEnter enterCafeteria;      /* 0x310 */
    ArenaEnter enterDefault;        /* 0x33C */
} ArenaReaperBeastData;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[2];
    unsigned char unk_47;           /* 0x47 */
    char pad_48[0xC];
    Navigate *navigate;             /* 0x54 */
    void *data;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern unsigned int G_levelId;
extern WorldGrid G_dynaGrid[];
extern float D_L03_002D55B0;
extern float D_L03_002D55B4;

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(ArenaMoveAndFight *self, Moby *controller, unsigned int slot);
extern void SetSpawnInfo__10ArenaEnterP4MobyPv(ArenaEnter *self, Moby *spawner, void *info);
extern void SetEnemyControllerData__10ArenaEnterP4MobyUi(ArenaEnter *self, Moby *controller, unsigned int slot);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void Update__17ArenaStateMachinef(StateMachine *self, float dt);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *matrix, float x, float y, float z);

static __inline__ void SetFlags(Moby *moby, int mask)
{
    moby->flags |= mask;
}

static __inline__ void ClearFlags(Moby *moby, int mask)
{
    moby->flags &= ~mask;
}

static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GridAttributes(const Moby *moby)
{
    const FormRecord *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void StartEnter(ArenaReaperBeastData *data, ArenaEnter *enter, Moby *spawner, void *info)
{
    SetSpawnInfo__10ArenaEnterP4MobyPv(enter, spawner, info);
    SetEnemyControllerData__10ArenaEnterP4MobyUi(enter, data->controller, data->controllerSlot);
    SetActiveState__12StateMachineP5State(&data->machine, &enter->base);
}

static __inline__ EnemySlot *GetSlot(const Moby *controller, unsigned int slot)
{
    return &((EnemySlot *)controller->data)[slot];
}

int ArenaReaperBeast_KickoffMoby__FP4MobyN20Pv(Moby *self, Moby *controller, Moby *spawner, void *info)
{
    ArenaReaperBeastData *data = self->data;
    Navigate *navigate = self->navigate;
    int isBig = self->type->forms[self->form].hash == 0x93DC5219;
    WorldGridTransientLink *link;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    ClearFlags(self, 0x20);
    SetFlags(self, 0x40000);
    data->controller = controller;
    if (isBig) {
        data->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, navigate, D_L03_002D55B4, D_L03_002D55B4);
    } else {
        data->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, navigate, D_L03_002D55B0, D_L03_002D55B0);
    }
    GetSlot(data->controller, data->controllerSlot)->flags |= 0x100;
    SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(&data->moveAndFight, data->controller, data->controllerSlot);

    switch (G_levelId) {
    case 3:
        StartEnter(data, &data->enterPrison, spawner, info);
        break;
    case 9:
        StartEnter(data, &data->enterCafeteria, spawner, info);
        break;
    case 14:
    case 25:
        StartEnter(data, &data->enterDefault, spawner, info);
        break;
    default:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 0;
    }

    link = &data->link;
    attributes = GridAttributes(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    }
    data->active = 1;
    Update__17ArenaStateMachinef(&data->machine, 0.0f);
    if (isBig) {
        self->unk_47 = 1;
        SetFlags(self, 0x800000);
        SetFlags(self, 0x40000);
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self, 1.6f, 1.6f, 1.6f);
    }
    return 1;
}
