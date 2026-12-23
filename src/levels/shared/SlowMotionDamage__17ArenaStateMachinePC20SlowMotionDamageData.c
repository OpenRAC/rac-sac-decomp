/* SlowMotionDamage__17ArenaStateMachinePC20SlowMotionDamageData -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies slow motion damage with the rate for the enemy's kind: one rate
 * when its content answers the query, the other one otherwise.
 */

struct Content;

typedef struct ContentVTable {
    char pad_00[0x38];
    short delta;                    /* 0x38 */
    short index;                    /* 0x3A */
    int (*query)(void *self);       /* 0x3C */
} ContentVTable;

typedef struct Content {
    int field_00;                   /* 0x00 */
    ContentVTable *vtable;          /* 0x04 */
} Content;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    Content *state;                 /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    void *first;                    /* 0x00 */
    void *current;                  /* 0x04 */
    void *previous;                 /* 0x08 */
    void *owner;                    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct SlowMotionDamageData {
    float time;                     /* 0x00 */
    float specialRate;              /* 0x04 */
    float rate;                     /* 0x08 */
} SlowMotionDamageData;

extern void SlowMotionDamage__17ArenaStateMachineff(ArenaStateMachine *self, float rate, float time);

static __inline__ Content *GetContent(Moby *moby)
{
    Content *content = 0;

    if (moby->type->info->flags & 0x10000) {
        content = moby->state;
    }
    return content;
}

void SlowMotionDamage__17ArenaStateMachinePC20SlowMotionDamageData(ArenaStateMachine *self,
                                                                   const SlowMotionDamageData *data)
{
    Content *content = GetContent(self->moby);

    if (content != 0 && content->vtable->query((char *)content + content->vtable->delta)) {
        SlowMotionDamage__17ArenaStateMachineff(self, data->specialRate, data->time);
    } else {
        SlowMotionDamage__17ArenaStateMachineff(self, data->rate, data->time);
    }
}
