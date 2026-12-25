/* Update__13EnemyTakeDownf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the enemy by the translation of the current animation frame, keeps it on the
 * navigation mesh and sets a flag of its behavior. The results of the position check and of
 * the flag change are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

struct Navigate;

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
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    const MobyType *type;       /* 0x40 */
    char pad_44[0x14];
    Behavior *state;            /* 0x58 */
} Moby;

typedef struct EnemyMachine {
    char pad_00[0xC];
    AnimTranslator *translator; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} EnemyMachine;

typedef struct EnemyTakeDown {
    char pad_00[0x4];
    EnemyMachine *machine;      /* 0x04 */
    char pad_08[0x18];
    const struct Navigate *navigate;    /* 0x20 */
} EnemyTakeDown;

extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ Behavior *GetBehavior(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? moby->state : 0;
}

static __inline__ void ChangeFlags(Behavior *behavior, int keep, int set)
{
    if (behavior != 0)
        behavior->table->changeFlags.call((char *)behavior + behavior->table->changeFlags.offset, keep, set);
}

static __inline__ void AddHorizontal(VEC4 *out, const VEC4 *pos, const VEC3 *move)
{
    out->x = pos->x + move->x;
    out->z = pos->z + move->z;
}

void Update__13EnemyTakeDownf(EnemyTakeDown *self, float dt)
{
    EnemyMachine *machine = self->machine;
    AnimTranslator *translator = machine->translator;
    Moby *moby = machine->moby;

    if (translator->ended == 0) {
        AddHorizontal(&moby->pos, &moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(translator));
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &moby->pos, 0, 4);
        MOBY_Moved__FP4Moby(moby);
        ChangeFlags(GetBehavior(moby), -1, 0x8);
    }
}
