/* GCSPOPPLER_DestroyActor__FP16GCSPOPPLER_Actor -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases an actor's sound, runs the leave callback of its current state and
 * the destroy callback of every state, then hides and deletes its model.
 * Adapted from rac-sac-decomp src/levels/shared/GCSMINI_DestroyActor__FP13GCSMINI_Actor.c.
 */

struct GCSPOPPLER_Actor;
struct ApeObj;

typedef void (*StateCallback)(struct GCSPOPPLER_Actor *self);

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;                     /* 0x08 */
    int field_0C;
} GCSSOUND_Handle;

/* Virtual table entry of the old C++ object model. */
typedef struct VirtualEntry {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*method)(void *self);             /* 0x04 */
} VirtualEntry;

typedef struct ApeObj {
    char pad_00[0xC];
    const VirtualEntry *vtable;             /* 0x0C */
} ApeObj;

typedef struct GCSPOPPLER_Actor {
    struct GCSPOPPLER_Actor *next;          /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x2C8];
    GCSSOUND_Handle sound;                  /* 0x2D0 */
    ApeObj *model;                          /* 0x2E0 */
} GCSPOPPLER_Actor;

typedef struct StateInfo {
    StateCallback create;                   /* 0x00 */
    StateCallback destroy;                  /* 0x04 */
    StateCallback enter;                    /* 0x08 */
    StateCallback leave;                    /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C188;
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void LeaveState(GCSPOPPLER_Actor *self)
{
    const StateInfo *info = &D_L24_0025C188.states[self->state];
    StateCallback leave = info->leave;

    if (leave != 0) {
        leave(self);
    }
}

void GCSPOPPLER_DestroyActor__FP16GCSPOPPLER_Actor(GCSPOPPLER_Actor *self)
{
    const StateInfo *info;
    const StateInfo *end;

    GCSSOUND_Stop__FP15GCSSOUND_Handle(&self->sound);
    GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(&self->sound);

    LeaveState(self);

    info = D_L24_0025C188.states;
    end = info + D_L24_0025C188.count;
    for (; info != end; info++) {
        if (info->destroy != 0) {
            info->destroy(self);
        }
    }

    if (self->model != 0) {
        SetVisible__6ApeObjbT1(self->model, 0, 0);
        self->model->vtable[2].method((char *)self->model + self->model->vtable[2].delta);
    }
}
