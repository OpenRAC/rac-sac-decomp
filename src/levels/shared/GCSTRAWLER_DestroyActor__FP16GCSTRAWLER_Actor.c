/* GCSTRAWLER_DestroyActor__FP16GCSTRAWLER_Actor -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts a trawler down: its sounds, the current state and every state's own
 * data, the tractor beam, the animation compositor and the model instance.
 */

typedef struct VEntry {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void *fn;                               /* 0x04 */
} VEntry;

typedef struct Compositor {
    char pad_00[0x24];
    const VEntry *vtable;                   /* 0x24 */
} Compositor;

typedef struct ApeObj {
    char pad_00[0xC];
    const VEntry *vtable;                   /* 0x0C */
} ApeObj;

typedef struct GCSSOUND_Handle {
    char pad_00[0x10];
} GCSSOUND_Handle;

typedef struct PAR_Group {
    char pad_00[0x10];
    unsigned short system;                  /* 0x10 */
    char pad_12[0x16];
} PAR_Group;

typedef struct Config {
    int type;                               /* 0x00 */
} Config;

typedef struct GCSTRAWLER_Actor {
    struct GCSTRAWLER_Actor *next;          /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[3];
    unsigned char tractorOn;                /* 0x00B */
    char pad_00C[0x30];
    PAR_Group tractor;                      /* 0x03C */
    char pad_064[0x2E0];
    const Config *config;                   /* 0x344 */
    char pad_348[0x10];
    Compositor *compositor;                 /* 0x358 */
    char pad_35C[0x12];
    unsigned char field_36E;                /* 0x36E */
    char pad_36F[0x151];
    GCSSOUND_Handle engineSound;            /* 0x4C0 */
    GCSSOUND_Handle tractorSound;           /* 0x4D0 */
    ApeObj *geom;                           /* 0x4E0 */
} GCSTRAWLER_Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    void (*destroy)(struct GCSTRAWLER_Actor *self); /* 0x04 */
    void (*enter)(struct GCSTRAWLER_Actor *self);   /* 0x08 */
    void (*exit)(struct GCSTRAWLER_Actor *self);    /* 0x0C */
    int unk_10;                             /* 0x10 */
    void (*postAnimate)(struct GCSTRAWLER_Actor *self); /* 0x14 */
    int unk_18;                             /* 0x18 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C608[];

extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void GCS_StopTractorClank__Fv(void);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void ExitState(GCSTRAWLER_Actor *self)
{
    const StateTable *table = &D_L24_0025C608[self->config->type];
    const StateInfo *info = &table->states[self->state];

    if (info->exit != 0) {
        info->exit(self);
    }
}

static __inline__ void DestroyStates(GCSTRAWLER_Actor *self)
{
    const StateTable *table = &D_L24_0025C608[self->config->type];
    const StateInfo *info = table->states;
    const StateInfo *end = info + table->count;

    for (; info != end; info++) {
        if (info->destroy != 0) {
            info->destroy(self);
        }
    }
}

static __inline__ void DeleteCompositor(Compositor *compositor)
{
    const VEntry *entry = &compositor->vtable[2];

    ((void (*)(void *, int))entry->fn)((char *)compositor + entry->delta, 3);
}

static __inline__ void ReleaseGeom(ApeObj *geom)
{
    const VEntry *entry = &geom->vtable[2];

    ((void (*)(void *))entry->fn)((char *)geom + entry->delta);
}

void GCSTRAWLER_DestroyActor__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self)
{
    GCSSOUND_Stop__FP15GCSSOUND_Handle(&self->engineSound);
    GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(&self->engineSound);
    ExitState(self);
    DestroyStates(self);
    self->field_36E = 0;
    if (self->tractor.system != 0xFFFF) {
        PAR_DestroyGroup__FP9PAR_Group(&self->tractor);
    }
    if (self->tractorOn) {
        GCS_StopTractorClank__Fv();
        GCSSOUND_Stop__FP15GCSSOUND_Handle(&self->tractorSound);
    }
    GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(&self->tractorSound);
    if (self->compositor != 0) {
        DeleteCompositor(self->compositor);
        self->compositor = 0;
    }
    if (self->geom != 0) {
        SetVisible__6ApeObjbT1(self->geom, 0, 0);
        ReleaseGeom(self->geom);
    }
}
