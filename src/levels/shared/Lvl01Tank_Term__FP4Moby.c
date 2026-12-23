/* Lvl01Tank_Term__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the tank: takes it out of the world grid, gives back its attack slot, blows it
 * up when it was dying and ends its states and effects.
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
    char pad_18[8];
    unsigned int shrapnel;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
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

typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;            /* 0x00 */
    struct Effect *prev;            /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                   /* 0x00 */
} EffectList;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerData;

typedef struct State {
    int unk_00;
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct TankParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} TankParams;

typedef struct TankState {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    StateMachine machine;           /* 0x020 */
    char pad_028[0x20C];
    State death;                    /* 0x234 */
    char pad_238[0xAB];
    unsigned char slot;             /* 0x2E3 */
    EffectList effects;             /* 0x2E4 */
} TankState;

extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void *memset(void *dst, int value, unsigned int size);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void Terminate__12StateMachine(StateMachine *self);

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(Moby *controller, unsigned int slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->state;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1)
            data->numActive--;
        memset(entry, 0, sizeof(AttackSlot));
    }
}

/* Two methods of an effect: ending it on the enemy tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

void Lvl01Tank_Term__FP4Moby(Moby *self)
{
    TankParams *params;
    TankState *state;

    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    params = self->params;
    state = self->state;
    UnlinkTransient(&state->link);
    ReleaseSlot(params->controller, state->slot);
    if (IsInState(&state->machine, &state->death)) {
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix,
                                                    self->type->forms[self->form].shrapnel);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(
            21, (const VEC3 *)&self->matrix.row[3]);
    }
    Terminate__12StateMachine(&state->machine);
    DestroyEffects(&state->effects, self);
}
