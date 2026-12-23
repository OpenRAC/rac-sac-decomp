/* Chuunin_Term__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the enemy out of its list, destroys its smoke and the attached objects,
 * and keeps a killed enemy from coming back after a checkpoint.
 */

typedef struct Link {
    struct Link *next;              /* 0x00 */
    char pad_04[0x10];
    struct Link *previous;          /* 0x14 */
} Link;

typedef struct PAR_Group {
    char pad_00[0x1C];
} PAR_Group;

typedef struct Moby Moby;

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

typedef struct ChuuninContent {
    char pad_00[8];
    Link link;                      /* 0x008 */
    char pad_20[0x198];
    PAR_Group smoke;                /* 0x1B8 */
    AttachmentList attachments;     /* 0x1D4 */
} ChuuninContent;

struct Moby {
    char pad_00[0x58];
    ChuuninContent *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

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

void Chuunin_Term__FP4Moby(Moby *self)
{
    ChuuninContent *content = self->state;

    Unlink(&content->link);
    PAR_DestroyGroup__FP9PAR_Group(&content->smoke);
    DeleteAll(&content->attachments, self);
    if (self->flags & 8) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
