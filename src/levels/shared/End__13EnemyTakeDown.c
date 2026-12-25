/* End__13EnemyTakeDown -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the take-down: stops the animation translator, or, when it has been stopped already,
 * clears the flag on the part of the attached moby; then clears a flag of the behavior of the
 * enemy. The result of the flag change is not used.
 */

typedef struct AnimTranslator {
    char pad_00[0x74];
    unsigned char ended;        /* 0x74 */
} AnimTranslator;

typedef struct BehaviorMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, int keep, int set);
} BehaviorMethod;

typedef struct BehaviorTable {
    char pad_00[0x10];
    BehaviorMethod changeFlags; /* 0x10 */
} BehaviorTable;

/* The part all enemies have at the start of their state. */
typedef struct Behavior {
    float health;               /* 0x00 */
    const BehaviorTable *table; /* 0x04 */
} Behavior;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;      /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    const MobyType *type;       /* 0x40 */
    char pad_44[0x14];
    Behavior *state;            /* 0x58 */
} Moby;

typedef struct Attachment {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} Attachment;

typedef struct AttachedMoby {
    char pad_00[0x58];
    Attachment *parts;          /* 0x58 */
} AttachedMoby;

typedef struct EnemyMachine {
    char pad_00[0xC];
    AnimTranslator *translator; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} EnemyMachine;

typedef struct EnemyTakeDown {
    char pad_00[0x4];
    EnemyMachine *machine;      /* 0x04 */
    char pad_08[8];
    const unsigned char *joint; /* 0x10 */
    AttachedMoby *attachment;   /* 0x14 */
} EnemyTakeDown;

extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);

static __inline__ Behavior *GetBehavior(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? moby->state : 0;
}

static __inline__ void ChangeFlags(Behavior *behavior, int keep, int set)
{
    if (behavior != 0)
        behavior->table->changeFlags.call((char *)behavior + behavior->table->changeFlags.offset, keep, set);
}

static __inline__ Attachment *GetPart(AttachedMoby *moby, int index)
{
    return &moby->parts[index];
}

void End__13EnemyTakeDown(EnemyTakeDown *self)
{
    EnemyMachine *machine = self->machine;
    Moby *moby = machine->moby;
    AnimTranslator *translator = machine->translator;

    if (translator->ended == 0)
        AnimTranslator_Stop__FP14AnimTranslator(translator);
    else if (self->attachment != 0)
        GetPart(self->attachment, *self->joint)->flags &= ~0x10;
    ChangeFlags(GetBehavior(moby), ~0x8, 0);
}
