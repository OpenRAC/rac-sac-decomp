/* OnFinishReadFile__14MemCardManageriPv -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completion callback for a memory card file read. A successful read checks the
 * magic number when asked to and hands the file on to the next task; an empty or
 * failed one marks the card's entry and reports a task error. The retail code
 * also has two branches with the same error report, one for a result of zero.
 */

typedef struct MemCardReadArgs {
    int file;                               /* 0x00 */
    void *buffer;                           /* 0x04 */
    int size;                               /* 0x08 */
    unsigned char checkMagic;               /* 0x0C */
    int card;                               /* 0x10 */
    unsigned char markError;                /* 0x14 */
} MemCardReadArgs;

typedef struct MemCardTask {
    int id;                                 /* 0x00 */
    int (*start)(void *args);               /* 0x04 */
} MemCardTask;

typedef struct MemCardTaskRec {
    MemCardTask *task;                      /* 0x00 */
    int file;                               /* 0x04: first argument of the file tasks */
    char args[0x3C];                        /* 0x08 */
} MemCardTaskRec;

typedef struct MemCardInfo {
    char pad_00[0xC];
    int flags;                              /* 0x0C */
} MemCardInfo;

typedef struct MemCardManager {
    MemCardInfo cards[2];                   /* 0x000 */
    char pad_020[0xD4];
    MemCardTaskRec tasks[8];                /* 0x0F4 */
    int taskCount;                          /* 0x314 */
    int taskIndex;                          /* 0x318 */
} MemCardManager;

typedef struct MemCardManagerRef { MemCardManager *p; } MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int id, int result, int index, int count);

static __inline__ MemCardInfo *GetCard(MemCardManager *self, int card)
{
    return &self->cards[card];
}

static __inline__ MemCardTaskRec *NextTask(MemCardManager *self)
{
    if (self->taskCount == 0 || self->taskIndex == self->taskCount - 1) {
        return 0;
    }
    return &self->tasks[self->taskIndex + 1];
}

static __inline__ void ReportError(MemCardManager *self, int result)
{
    SetTaskError__14MemCardManagerPCciiii(self, 0, self->tasks[self->taskIndex].task->id, result, self->taskIndex, self->taskCount);
}

int OnFinishReadFile__14MemCardManageriPv(int result, void *data)
{
    MemCardReadArgs *args = (MemCardReadArgs *)data;

    if (result > 0) {
        MemCardTaskRec *next;

        if (args->checkMagic) {
            MemCardInfo *card = GetCard(_14MemCardManager$s_singletonInstance.p, args->card);

            if (*(unsigned int *)args->buffer == 0xE43DD9CF) {
                card->flags &= ~0x10;
            } else {
                card->flags |= 0x10;
            }
        }
        next = NextTask(_14MemCardManager$s_singletonInstance.p);
        if (next != 0) {
            if (next->task->id == 3 || next->task->id == 5 || next->task->id == 6 || next->task->id == 10) {
                next->file = args->file;
            }
        }
        return 1;
    }

    if (args->markError) {
        GetCard(_14MemCardManager$s_singletonInstance.p, args->card)->flags |= 0x20;
    } else {
        GetCard(_14MemCardManager$s_singletonInstance.p, args->card)->flags &= ~0x20;
    }
    if (result == 0) {
        ReportError(_14MemCardManager$s_singletonInstance.p, 0);
    } else {
        ReportError(_14MemCardManager$s_singletonInstance.p, result);
    }
    return 0;
}
