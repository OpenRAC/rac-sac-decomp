/* ZillaBot_Term__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts ZillaBot down: unlinks it from the world grid, ends every stacked
 * state, frees the pooled electric arcs and stops its looping sound.
 */

typedef struct Moby Moby;
typedef struct Electric_Data Electric_Data;
typedef struct State State;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct StateMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, Moby *moby);   /* 0x04 */
} StateMethod;

typedef struct StateRemoveMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, Moby *moby);  /* 0x04 */
} StateRemoveMethod;

typedef struct StateTable {
    StateMethod unk_00[2];          /* 0x00 */
    StateRemoveMethod remove;             /* 0x10 */
    StateMethod unk_18;             /* 0x18 */
    StateMethod end;                /* 0x20 */
} StateTable;

struct State {
    char pad_00[8];
    const StateTable *methods;      /* 0x08 */
};

typedef struct StateMachine {
    State *current;                 /* 0x00 */
} StateMachine;

typedef struct ElectricArc {
    Electric_Data *data[3];         /* 0x00 */
} ElectricArc;

typedef struct ZillaBotState {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x28];
    ElectricArc arcs[3];            /* 0x048 */
    char pad_06C[0x128];
    unsigned int sound;             /* 0x194 */
    char pad_198[0x1C];
    StateMachine states;            /* 0x1B4 */
} ZillaBotState;

struct Moby {
    char pad_00[0x58];
    ZillaBotState *state;           /* 0x58 */
};

extern void Electric_FreePooledData__FP13Electric_Data(Electric_Data *data);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void EndAll(StateMachine *states, Moby *moby)
{
    while (states->current != 0) {
        State *state = states->current;

        state->methods->end.call((char *)state + state->methods->end.delta, moby);
        state->methods->remove.call((char *)state + state->methods->remove.delta, moby);
    }
}

void ZillaBot_Term__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;
    unsigned int i;
    unsigned int j;

    Unlink(&state->link);
    EndAll(&state->states, self);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            Electric_FreePooledData__FP13Electric_Data(state->arcs[i].data[j]);
    }
    if (SOUND_IsHandleValid__FUi(state->sound))
        SOUND_StopPositionalSound__FUib(state->sound, 1);
}
