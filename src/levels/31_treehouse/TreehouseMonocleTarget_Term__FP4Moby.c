/* TreehouseMonocleTarget_Term__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the object out of the dynamic grid, then stops and removes every
 * callback still attached to it.
 */

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Callback;
struct Moby;

typedef struct {
    char pad_00[0x10];
    short removeDelta;              /* 0x10 */
    short removeIndex;
    void (*remove)(void *self, struct Moby *moby);
    char pad_18[8];
    short endDelta;                 /* 0x20 */
    short endIndex;
    int (*end)(void *self, struct Moby *moby);
} CallbackMethods;

typedef struct Callback {
    char pad_00[8];
    CallbackMethods *vtable;        /* 0x08 */
} Callback;

typedef struct {
    Callback *first;                /* 0x00 */
    unsigned short gridEntry;       /* 0x04 */
    char pad_06;
    unsigned char grid;             /* 0x07 */
} State;

typedef struct Moby {
    char pad_00[0x58];
    State *state;                   /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

static __inline__ void RemoveAll(State *state, Moby *moby)
{
    while (state->first != 0) {
        Callback *callback = state->first;

        callback->vtable->end((char *)callback + callback->vtable->endDelta, moby);
        callback->vtable->remove((char *)callback + callback->vtable->removeDelta, moby);
    }
}

void TreehouseMonocleTarget_Term__FP4Moby(Moby *moby)
{
    State *state = moby->state;

    Release(&G_dynaGrid[state->grid], &state->gridEntry);
    RemoveAll(state, moby);
}
