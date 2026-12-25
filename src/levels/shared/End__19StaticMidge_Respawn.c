/* End__19StaticMidge_Respawn -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the respawn: clears a flag of the midge, puts it back into the grid and adds it
 * to its enemy controller again. The result of the virtual call is not used.
 */

/* One virtual method; entry 2 is taken to be the collision filter setter, which has these arguments. */
typedef struct VtEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)(void *self, int keep, int add); /* 0x04 */
} VtEntry;

typedef struct StaticMidgeContent {
    char pad_00[4];
    const VtEntry *vtable; /* 0x04 */
    char pad_08[0x4B];
    unsigned char slot;             /* 0x53 */
    char pad_54[0x39C];
    unsigned char active;           /* 0x3F0 */
    char pad_3F1[3];
    int unk_3F4;                    /* 0x3F4 */
} StaticMidgeContent;

typedef struct Navigate {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *params;               /* 0x54 */
    StaticMidgeContent *state;      /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_Respawn {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_Respawn;

extern void StaticMidge_Moved__FP4Moby(Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);

void End__19StaticMidge_Respawn(StaticMidge_Respawn *self)
{
    Moby *moby = self->context->moby;
    StaticMidgeContent *content = moby->state;
    Navigate *navigate = moby->params;

    content->vtable[2].func((char *)content + content->vtable[2].delta, ~8, 0);
    StaticMidge_Moved__FP4Moby(moby);
    content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, moby, navigate, 0.5f, 0.5f);
    content->active = 1;
    content->unk_3F4 = 0;
}
