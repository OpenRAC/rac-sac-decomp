/* JobStartMemCardGetDirInfo__14MemCardManagerPCc -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the tasks that read the directory of the memory card: the card is
 * checked first, then a fixed path and the given directory follow. Starts
 * the first task and tells whether the job is under way.
 */

/* What a task is given: the request of a card check, or a directory name. */
typedef union MemCardTaskArgs {
    struct {
        int port;                           /* 0x00 */
        unsigned char checkFormat;          /* 0x04 */
        unsigned char sync;                 /* 0x05 */
    } card;
    struct {
        int port;                           /* 0x00 */
        const char *name;                   /* 0x04 */
    } dir;
    unsigned char bytes[0x40];
} MemCardTaskArgs;

typedef struct MemCardTask {
    int id;                                 /* 0x00 */
    int (*start)(void *args);               /* 0x04 */
} MemCardTask;

typedef struct MemCardTaskRec {
    MemCardTask *task;                      /* 0x00 */
    MemCardTaskArgs args;                   /* 0x04 */
} MemCardTaskRec;

typedef struct MemCardManager {
    char pad_000[0xF4];
    MemCardTaskRec tasks[8];                /* 0x0F4 */
    int taskCount;                          /* 0x314 */
    int taskIndex;                          /* 0x318 */
    unsigned char idle;                     /* 0x31C */
} MemCardManager;

extern const char D_FE_0011AF68[];

extern void AddTask__14MemCardManageri(MemCardManager *self, int id);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

static __inline__ MemCardTaskArgs *LastTaskArgs(MemCardManager *self)
{
    return &self->tasks[self->taskCount - 1].args;
}

static __inline__ int StartFirstTask(MemCardManager *self)
{
    if (self->tasks[0].task->start(&self->tasks[0].args) != 0) {
        return 1;
    }
    OnTaskFailed__14MemCardManager(self);
    return 0;
}

int JobStartMemCardGetDirInfo__14MemCardManagerPCc(MemCardManager *self, const char *name)
{
    MemCardTaskArgs *args;

    if (self->idle == 0) {
        return 0;
    }

    AddTask__14MemCardManageri(self, 1);
    args = LastTaskArgs(self);
    args->card.port = 0;
    args->card.checkFormat = 1;
    args->card.sync = 1;

    AddTask__14MemCardManageri(self, 12);
    args = LastTaskArgs(self);
    args->dir.port = 0;
    args->dir.name = D_FE_0011AF68;

    AddTask__14MemCardManageri(self, 13);
    args = LastTaskArgs(self);
    args->dir.port = 0;
    args->dir.name = name;

    if (self->taskCount <= 0) {
        return 0;
    }
    return StartFirstTask(self);
}
