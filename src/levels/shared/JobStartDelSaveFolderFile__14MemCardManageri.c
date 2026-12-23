/* JobStartDelSaveFolderFile__14MemCardManageri -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the tasks that delete the files of the save folder: the save itself, its
 * three icons, the icon description and the corruption check file. Starts the
 * first task and tells whether the job is under way.
 */

/* What a task is given: here the file to delete. */
typedef union MemCardTaskArgs {
    struct {
        const char *name;                   /* 0x00 */
        int port;                           /* 0x04 */
    } del;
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

extern void AddTask__14MemCardManageri(MemCardManager *self, int id);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

extern const char *GetSaveFileName__14MemCardManager(void);
extern const char *GetViewIconFileName__14MemCardManager(void);
extern const char *GetCopyIconFileName__14MemCardManager(void);
extern const char *GetDelIconFileName__14MemCardManager(void);
extern const char *GetIconSysFileName__14MemCardManager(void);
extern const char *GetCorruptionDetectionFileName__14MemCardManager(void);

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

int JobStartDelSaveFolderFile__14MemCardManageri(MemCardManager *self, int port)
{
    MemCardTaskArgs *args;

    if (self->idle == 0) {
        return 0;
    }

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetSaveFileName__14MemCardManager();
    args->del.port = port;

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetViewIconFileName__14MemCardManager();
    args->del.port = port;

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetCopyIconFileName__14MemCardManager();
    args->del.port = port;

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetDelIconFileName__14MemCardManager();
    args->del.port = port;

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetIconSysFileName__14MemCardManager();
    args->del.port = port;

    AddTask__14MemCardManageri(self, 15);
    args = LastTaskArgs(self);
    args->del.name = GetCorruptionDetectionFileName__14MemCardManager();
    args->del.port = port;

    if (self->taskCount <= 0) {
        return 0;
    }
    return StartFirstTask(self);
}
