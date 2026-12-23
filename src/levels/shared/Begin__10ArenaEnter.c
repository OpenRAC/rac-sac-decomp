/* Begin__10ArenaEnter -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the entry of the enemy in its controller as entering and shows the
 * enemy; an enemy without a controller is destroyed.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct EnemySpawn {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} EnemySpawn;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    EnemySpawn *spawns;         /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
} Moby;

typedef struct ArenaBrain {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} ArenaBrain;

typedef struct ArenaEnter {
    int field_00;
    ArenaBrain *brain;          /* 0x04 */
    char pad_08[0xC];
    void *nav;                  /* 0x14 */
    Moby *controller;           /* 0x18 */
    unsigned int index;         /* 0x1C */
} ArenaEnter;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ EnemySpawn *GetSpawn(Moby *controller, unsigned int index)
{
    return &controller->spawns[index];
}

void Begin__10ArenaEnter(ArenaEnter *self)
{
    if (self->controller == 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->brain->moby, 1, 1, 1);
    } else {
        GetSpawn(self->controller, self->index)->flags |= 0x10;
        GetSpawn(self->controller, self->index)->flags |= 0x4;
        self->brain->moby->flags &= ~0x400;
    }
}
