/* End__10ArenaEnter -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the enemy on a valid spot of the navigation mesh and marks its entry in
 * the controller as no longer entering.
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

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);

static __inline__ EnemySpawn *GetSpawn(Moby *controller, unsigned int index)
{
    return &controller->spawns[index];
}

void End__10ArenaEnter(ArenaEnter *self)
{
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->nav, &self->brain->moby->pos, 0, 4);
    GetSpawn(self->controller, self->index)->flags &= ~0x10;
    GetSpawn(self->controller, self->index)->flags &= ~0x4;
}
