/* OnFinishWriteFile__14MemCardManageriPv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completion callback for a memory card file write. A positive result hands the
 * file on to the next task if that one works on a file and returns 1; anything
 * else reports a task error and returns 0.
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

int OnFinishWriteFile__14MemCardManageriPv(int result, MemCardTaskArg *arg)
{
    if (result == 0) {
        FailCurrentTask(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    if (result > 0) {
        MemCardTask *next = GetNextTask(_14MemCardManager$s_singletonInstance.instance);

        if (next != 0) {
            int id = next->type->id;

            if (id == 3 || id == 5 || id == 6 || id == 10) {
                next->arg.fileId = arg->fileId;
            }
        }
        return 1;
    }
    FailCurrentTask(_14MemCardManager$s_singletonInstance.instance, result);
    return 0;
}
