/* SetTargetCollisionFilter__15StealthTakeDownii -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the collision filter to the enemy content of the target moby.
 */

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

typedef struct EnemyContent {
    int unk_00;
    const VirtualEntry *vtable; /* 0x04 */
} EnemyContent;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;   /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    EnemyContent *state;        /* 0x58 */
} Moby;

typedef struct StealthTakeDown {
    char pad_00[0x10];
    Moby *target;               /* 0x10 */
} StealthTakeDown;

static __inline__ EnemyContent *GetEnemyContent(Moby *moby)
{
    if (moby->type->collision->flags & 0x4000) {
        return moby->state;
    }
    return 0;
}

void SetTargetCollisionFilter__15StealthTakeDownii(StealthTakeDown *self, int include, int exclude)
{
    EnemyContent *content = GetEnemyContent(self->target);
    const VirtualEntry *entry = &content->vtable[2];

    entry->function((char *)content + entry->delta, include, exclude);
}
