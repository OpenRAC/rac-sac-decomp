/* OnFinishOpenFile__14MemCardManageriPv -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completion callback for a memory card file open. A valid file is kept and
 * handed on to the next task if that one works on a file; a failure is reported
 * unless the request allows it, and the card is marked as having no such file.
 */

typedef struct MemCardTaskType {
    int id;                             /* 0x00 */
    int (*start)(void *arg);            /* 0x04 */
} MemCardTaskType;

typedef struct MemCardTaskArg {
    int fileId;                         /* 0x00 */
    char pad_04[0x40 - 0x04];
} MemCardTaskArg;

typedef struct MemCardTask {
    MemCardTaskType *type;              /* 0x00 */
    MemCardTaskArg arg;                 /* 0x04 */
} MemCardTask;

typedef struct MemCardInfo {
    int type;                           /* 0x00 */
    int format;                         /* 0x04 */
    int free;                           /* 0x08 */
    int flags;                          /* 0x0C */
} MemCardInfo;

typedef struct MemCardManager {
    MemCardInfo card[2];                /* 0x000 */
    char pad_020[0xF4 - 0x20];
    MemCardTask tasks[8];               /* 0x0F4 */
    int numTasks;                       /* 0x314 */
    int currentTask;                    /* 0x318 */
    unsigned char field_31C;            /* 0x31C */
} MemCardManager;

typedef struct OpenFileArg {
    int port;                           /* 0x00 */
    char pad_04[0x0C - 0x04];
    int fileId;                         /* 0x0C */
    unsigned char mayFail;              /* 0x10 */
    unsigned char markMissing;          /* 0x11 */
} OpenFileArg;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int a, int b, int c, int d);

static __inline__ MemCardTask *GetNextTask(MemCardManager *self)
{
    if (self->numTasks == 0 || self->currentTask == self->numTasks - 1) {
        return 0;
    }
    return &self->tasks[self->currentTask + 1];
}

static __inline__ void FailCurrentTask(MemCardManager *self, int result)
{
    int current = self->currentTask;

    SetTaskError__14MemCardManagerPCciiii(self, 0, self->tasks[current].type->id, result, current, self->numTasks);
}

static __inline__ MemCardInfo *GetCard(MemCardManager *self, int port)
{
    return &self->card[port];
}

int OnFinishOpenFile__14MemCardManageriPv(int result, OpenFileArg *arg)
{
    if (result >= 0) {
        MemCardTask *next;

        arg->fileId = result;
        next = GetNextTask(_14MemCardManager$s_singletonInstance.instance);
        if (next != 0) {
            int id = next->type->id;

            if (id == 6 || (id == 5 || id == 10)) {
                next->arg.fileId = result;
            }
        }
        return 1;
    }
    arg->fileId = -1;
    if (!arg->mayFail) {
        FailCurrentTask(_14MemCardManager$s_singletonInstance.instance, result);
    }
    if (arg->markMissing) {
        GetCard(_14MemCardManager$s_singletonInstance.instance, arg->port)->flags |= 0x20;
    } else {
        GetCard(_14MemCardManager$s_singletonInstance.instance, arg->port)->flags &= ~0x20;
    }
    return 0;
}
