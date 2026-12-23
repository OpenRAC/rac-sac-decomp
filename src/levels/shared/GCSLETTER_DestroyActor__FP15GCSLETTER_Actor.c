/* GCSLETTER_DestroyActor__FP15GCSLETTER_Actor -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a letter away: leaves its current state, lets every state release what
 * it holds for the actor, then hides and releases the scene object.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSMINI_DestroyActor__FP13GCSMINI_Actor.c.
 */

struct ApeObj;

typedef struct ApeObjHook {
    char pad_00[0x10];
    short releaseOffset;                    /* 0x10 */
    void (*release)(void *self);            /* 0x14 */
} ApeObjHook;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjHook *hook;                 /* 0x0C */
} ApeObj;

typedef struct GCSLETTER_Actor {
    struct GCSLETTER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x244];
    ApeObj *object;                         /* 0x24C */
} GCSLETTER_Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    void (*destroy)(GCSLETTER_Actor *self); /* 0x04 */
    void (*enter)(GCSLETTER_Actor *self);   /* 0x08 */
    void (*leave)(GCSLETTER_Actor *self);   /* 0x0C */
    int unk_10[3];                          /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025B800;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void LeaveState(GCSLETTER_Actor *self)
{
    const StateInfo *info = &D_L24_0025B800.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
}

static __inline__ void ReleaseObject(ApeObj *object)
{
    object->hook->release((char *)object + object->hook->releaseOffset);
}

void GCSLETTER_DestroyActor__FP15GCSLETTER_Actor(GCSLETTER_Actor *self)
{
    const StateInfo *info;
    const StateInfo *end;

    LeaveState(self);
    info = D_L24_0025B800.states;
    end = info + D_L24_0025B800.count;
    for (; info != end; info++) {
        if (info->destroy != 0) {
            info->destroy(self);
        }
    }
    if (self->object != 0) {
        SetVisible__6ApeObjbT1(self->object, 0, 0);
        ReleaseObject(self->object);
    }
}
