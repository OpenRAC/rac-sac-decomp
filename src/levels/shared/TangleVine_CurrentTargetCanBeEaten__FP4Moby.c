/* TangleVine_CurrentTargetCanBeEaten__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the vine's target is an enemy whose content allows it to be
 * eaten.
 */

typedef struct VirtualEntry {
    short adjustment;               /* 0x00 */
    short index;                    /* 0x02 */
    void *(*function)(void *object); /* 0x04 */
} VirtualEntry;

typedef struct EnemyContent {
    char pad_00[8];
    const VirtualEntry *vtable;     /* 0x08 */
} EnemyContent;

typedef struct EnemyContext {
    char pad_00[4];
    EnemyContent *content;          /* 0x04 */
} EnemyContext;

typedef struct Enemy {
    char pad_00[4];
    const VirtualEntry *vtable;     /* 0x04 */
} Enemy;

typedef struct MobyDef {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyDef;

typedef struct MobyType {
    char pad_00[0x10];
    MobyDef *def;                   /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct TangleVineState {
    Moby *target;                   /* 0x00 */
} TangleVineState;

static __inline__ Enemy *GetEnemy(Moby *moby)
{
    return (moby->type->def->flags & 0x4000) ? (Enemy *)moby->state : 0;
}

static __inline__ EnemyContext *GetContext(Enemy *enemy)
{
    const VirtualEntry *entry = &enemy->vtable[1];

    return (EnemyContext *)entry->function((char *)enemy + entry->adjustment);
}

static __inline__ int CanBeEaten(EnemyContent *content)
{
    const VirtualEntry *entry = &content->vtable[11];

    return entry->function((char *)content + entry->adjustment) != 0;
}

int TangleVine_CurrentTargetCanBeEaten__FP4Moby(Moby *moby)
{
    Moby *target = ((TangleVineState *)moby->state)->target;

    if (target) {
        Enemy *enemy = GetEnemy(target);

        if (enemy) {
            EnemyContext *context = GetContext(enemy);

            if (context && context->content)
                return CanBeEaten(context->content);
        }
    }
    return 0;
}
