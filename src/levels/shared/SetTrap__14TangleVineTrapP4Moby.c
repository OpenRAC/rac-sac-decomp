/* SetTrap__14TangleVineTrapP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the trapped state the active one of the enemy and stores the trap moby.
 */

typedef struct EnemyContent EnemyContent;

typedef struct EnemyContentVtable {
    char pad_00[8];
    short stateMachineOffset;       /* 0x08 */
    short pad_0A;
    struct StateMachine *(*getEnemyStateMachine)(void *content);    /* 0x0C */
} EnemyContentVtable;

struct EnemyContent {
    int unk_00;                     /* 0x00 */
    const EnemyContentVtable *vtable;   /* 0x04 */
};

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct TrapOwner {
    int active;                     /* 0x00 */
    struct Moby *trap;              /* 0x04 */
    int drawFlags;                  /* 0x08 */
} TrapOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    TrapOwner *owner;               /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct TangleVineTrap {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} TangleVineTrap;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, TangleVineTrap *state);

/* Only enemies carry an enemy content in their state. */
static __inline__ EnemyContent *GetEnemyContent(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? (EnemyContent *)moby->state : 0;
}

void SetTrap__14TangleVineTrapP4Moby(TangleVineTrap *self, Moby *trap)
{
    EnemyContent *content = GetEnemyContent(self->machine->moby);
    const EnemyContentVtable *vtable = content->vtable;

    SetActiveState__12StateMachineP5State(
        vtable->getEnemyStateMachine((char *)content + vtable->stateMachineOffset), self);
    self->machine->owner->trap = trap;
}
