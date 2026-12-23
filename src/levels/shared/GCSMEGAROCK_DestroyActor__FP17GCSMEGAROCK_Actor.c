/* GCSMEGAROCK_DestroyActor__FP17GCSMEGAROCK_Actor -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases what an actor owns: stops its sound, leaves the current state, runs the
 * destroy callback of every state, then deletes the animation compositor and
 * hides and releases the model instance.
 */

typedef struct GCSMEGAROCK_Actor GCSMEGAROCK_Actor;

typedef struct StateFuncs {
    int unk_00;
    void (*destroy)(GCSMEGAROCK_Actor *actor);          /* 0x04 */
    int unk_08;
    void (*exit)(GCSMEGAROCK_Actor *actor);             /* 0x0C */
    int unk_10;
    void (*postAnimate)(GCSMEGAROCK_Actor *actor);      /* 0x14 */
    int unk_18;
} StateFuncs;

typedef struct StateSet {
    StateFuncs *states;
    int count;
} StateSet;

typedef struct VirtualEntry {
    short delta;
    short index;
    void (*func)();
} VirtualEntry;

typedef struct Compositor {
    char pad_00[0x24];
    VirtualEntry *vtable;       /* 0x24 */
} Compositor;

typedef struct ApeObj {
    char pad_00[0xC];
    VirtualEntry *vtable;       /* 0x0C */
} ApeObj;

struct GCSMEGAROCK_Actor {
    GCSMEGAROCK_Actor *next;    /* 0x000 */
    int state;                  /* 0x004 */
    char pad_008[0x59C];
    int *config;                /* 0x5A4 */
    char pad_5A8[0x34];
    Compositor *compositor;     /* 0x5DC */
    char pad_5E0[0x12];
    unsigned char unk_5F2;
    char pad_5F3[0x3C1];
    char sound[0x10];           /* 0x9B4 */
    ApeObj *instance;           /* 0x9C4 */
};

extern StateSet D_L24_0025C040[];
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(void *handle);
extern void GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(void *handle);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

void GCSMEGAROCK_DestroyActor__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *actor)
{
    StateFuncs *s;
    StateFuncs *end;
    StateSet *set;
    StateFuncs *current;
    void (*exit)(GCSMEGAROCK_Actor *);

    GCSSOUND_Stop__FP15GCSSOUND_Handle(actor->sound);
    GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(actor->sound);

    current = D_L24_0025C040[*actor->config].states + actor->state;
    exit = current->exit;
    if (exit)
        exit(actor);
    set = &D_L24_0025C040[*actor->config];
    s = set->states;
    end = s + set->count;
    for (; s != end; s++) {
        if (s->destroy)
            s->destroy(actor);
    }

    actor->unk_5F2 = 0;
    if (actor->compositor) {
        VirtualEntry *entry = &actor->compositor->vtable[2];
        entry->func((char *)actor->compositor + entry->delta, 3);
        actor->compositor = 0;
    }
    if (actor->instance) {
        VirtualEntry *entry;
        SetVisible__6ApeObjbT1(actor->instance, 0, 0);
        entry = &actor->instance->vtable[2];
        entry->func((char *)actor->instance + entry->delta);
    }
}
