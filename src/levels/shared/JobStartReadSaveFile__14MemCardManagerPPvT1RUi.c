/* JobStartReadSaveFile__14MemCardManagerPPvT1RUi -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the tasks that read the save file: it is opened, its header, its body
 * and the checksum that follows are read, and it is closed. Starts the first
 * task and tells whether the job is under way.
 */

/* What a task is given: the file to open, a block to read, or the file to
 * close. A handle of -1 is filled in once the file is open. */
typedef union MemCardTaskArgs {
    struct {
        int port;                           /* 0x00 */
        const char *name;                   /* 0x04 */
        int mode;                           /* 0x08 */
        int entry;                          /* 0x0C */
        unsigned char unk_10;               /* 0x10 */
        unsigned char unk_11;               /* 0x11 */
        unsigned char sync;                 /* 0x12 */
    } open;
    struct {
        int file;                           /* 0x00 */
        void *buffer;                       /* 0x04 */
        int size;                           /* 0x08 */
        unsigned char checkMagic;           /* 0x0C */
        int entry;                          /* 0x10 */
        unsigned char markError;            /* 0x14 */
    } read;
    struct {
        int file;                           /* 0x00 */
    } close;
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

int JobStartReadSaveFile__14MemCardManagerPPvT1RUi(MemCardManager *self, void **header, void **body, unsigned int *checksum)
{
    MemCardTaskArgs *args;

    if (self->idle == 0) {
        return 0;
    }

    AddTask__14MemCardManageri(self, 2);
    args = LastTaskArgs(self);
    args->open.name = GetSaveFileName__14MemCardManager();
    args->open.entry = -1;
    args->open.port = 0;
    args->open.mode = 1;
    args->open.unk_11 = 1;

    AddTask__14MemCardManageri(self, 5);
    args = LastTaskArgs(self);
    args->read.buffer = *header;
    args->read.size = 0xAC;
    args->read.file = -1;
    args->read.markError = 1;
    args->read.entry = 0;

    AddTask__14MemCardManageri(self, 5);
    args = LastTaskArgs(self);
    args->read.buffer = *body;
    args->read.size = 0x6EB80;
    args->read.file = -1;
    args->read.markError = 1;
    args->read.entry = 0;

    AddTask__14MemCardManageri(self, 5);
    args = LastTaskArgs(self);
    args->read.buffer = checksum;
    args->read.file = -1;
    args->read.size = 4;
    args->read.markError = 1;
    args->read.entry = 0;

    AddTask__14MemCardManageri(self, 3);
    args = LastTaskArgs(self);
    args->close.file = -1;

    if (self->taskCount <= 0) {
        return 0;
    }
    return StartFirstTask(self);
}
