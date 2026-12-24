/* Doppleganger_Term__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the attack slot at the enemy controller, unlinks the enemy from
 * its list, deletes the attached objects and keeps a killed enemy from
 * coming back after a checkpoint.
 * The slot is tested against 0xFF a second time when it is released, as in the
 * original code.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ControllerSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} ControllerSlot;

typedef struct ControllerState {
    ControllerSlot slots[12];       /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerState;

typedef struct Link {
    struct Link *next;              /* 0x00 */
    char pad_04[0x10];
    struct Link *previous;          /* 0x14 */
} Link;

struct Attachment;

typedef struct AttachmentVTable {
    char pad_00[0x10];
    short destroyDelta;             /* 0x10 */
    short destroyIndex;
    void (*destroy)(void *self, Moby *moby);
    char pad_18[8];
    short detachDelta;              /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, Moby *moby);
} AttachmentVTable;

typedef struct Attachment {
    char pad_00[8];
    AttachmentVTable *vtable;       /* 0x08 */
} Attachment;

typedef struct AttachmentList {
    Attachment *first;
} AttachmentList;

typedef struct DopplegangerParams {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[8];
    Link link;                      /* 0x08 */
    char pad_20[0x1C];
    unsigned char slot;             /* 0x3C */
    char pad_3D[3];
    AttachmentList attachments;     /* 0x40 */
} DopplegangerState;

extern void EnemyController_StopRanged__FP4MobyUi(Moby *controller, unsigned int slot);
extern void *memset(void *dst, int value, unsigned int size);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ int HasFlag(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsRanged(Moby *controller, unsigned int slot)
{
    ControllerState *state = controller->state;

    return HasFlag(state->slots[slot].flags, 5);
}

static __inline__ void ReleaseSlot(Moby *controller, unsigned int slot)
{
    if (slot != 0xFF) {
        ControllerState *state = controller->state;
        ControllerSlot *entry = &state->slots[slot];

        if (entry->flags & 1) {
            state->numActive--;
        }
        memset(entry, 0, sizeof(*entry));
    }
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous) {
        link->previous->next = link->next;
        if (link->next) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void DeleteAll(AttachmentList *list, Moby *moby)
{
    while (list->first) {
        Attachment *item = list->first;

        item->vtable->detach((char *)item + item->vtable->detachDelta, moby);
        item->vtable->destroy((char *)item + item->vtable->destroyDelta, moby);
    }
}

void Doppleganger_Term__FP4Moby(Moby *self)
{
    DopplegangerState *state = self->state;
    DopplegangerParams *params = self->params;

    if (state->slot != 0xFF) {
        if (IsRanged(params->controller, state->slot)) {
            EnemyController_StopRanged__FP4MobyUi(params->controller, state->slot);
        }
        ReleaseSlot(params->controller, state->slot);
    }
    Unlink(&state->link);
    DeleteAll(&state->attachments, self);
    if (self->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
