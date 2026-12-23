/* SensorDog_Spawn__FP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a sensor dog: registers it with its enemy controller, adds it to the
 * dynamic grid that fits its collision box and activates its first state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Doppleganger_Spawn__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult {
    unsigned short index;                   /* 0x00 */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *owner;               /* 0x04 */
} WorldGridIntersectResult;

typedef struct State {
    struct State *next;                     /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    State *previous;                        /* 0x08 */
    void *owner;                            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct Target {
    char pad_00[0x70];
    float unk_70;                           /* 0x70 */
} Target;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;                       /* 0x34 */
    char pad_38[0x1C];
    Target *unk_54;                         /* 0x54 */
} Navigate;

typedef struct SensorDogContent {
    char pad_00[8];
    WorldGridIntersectResult link;          /* 0x008 */
    int slot;                               /* 0x010 */
    char pad_14[0x70];
    StateMachine machine;                   /* 0x084 */
    char pad_98[0xF8];
    State idle;                             /* 0x190 */
    char pad_19C[0x3C];
    State unk_1D8;                          /* 0x1D8 */
    char pad_1E4[0xC];
    State intro;                            /* 0x1F0 */
} SensorDogContent;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    Navigate *params;                       /* 0x54 */
    SensorDogContent *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, int attributes);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate,
    float radius, float height);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
        attributes);
}

/* Boxes wider than 8 units go to the second grid. */
static __inline__ int GetGridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ int IsWaiting(const State *state)
{
    return state->machine->moby->mode == 2;
}

void SensorDog_Spawn__FP4Moby(Moby *self)
{
    WorldGridIntersectResult *link;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    SensorDogContent *state = self->state;
    Navigate *params = self->params;

    if (IsWaiting(&state->intro)) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->intro);
    } else {
        state->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params, 0.5f, 0.5f);
        link = &state->link;
        attributes = GetGridAttributes(self) | 0x10;
        if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner)) {
            AddToGrid(link, (VEC3 *)&min, (VEC3 *)&max, attributes,
                GetGridIndex((VEC3 *)&min, (VEC3 *)&max));
        }
        if (self->mode == 0) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->idle);
        } else {
            SetActiveState__12StateMachineP5State(&state->machine, &state->unk_1D8);
        }
    }
    if (params->unk_54 != 0) {
        params->unk_54->unk_70 = 0.5f;
    }
}
