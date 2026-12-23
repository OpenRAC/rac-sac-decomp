/* JobStartMemCardNewGameCheck__14MemCardManager -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the tasks that check the memory card before a new game: the card, the save
 * folder, the icon description and the corruption check file, whose value is then
 * read. Starts the first task and tells whether the job is under way.
 */

/* What a task is given, by the kind of task. */
typedef union MemCardTaskArgs {
    struct {
        int port;                           /* 0x00 */
        unsigned char checkFormat;          /* 0x04 */
        unsigned char sync;                 /* 0x05 */
    } card;
    struct {
        int port;                           /* 0x00 */
        const char *name;                   /* 0x04 */
        unsigned char isFolder;             /* 0x08 */
        unsigned char isCheckFile;          /* 0x09 */
        unsigned char isIconSys;            /* 0x0A */
    } dir;
    struct {
        int port;                           /* 0x00 */
        const char *name;                   /* 0x04 */
        int flags;                          /* 0x08 */
        int field_0C;                       /* 0x0C */
        unsigned char field_10;             /* 0x10 */
        unsigned char field_11;             /* 0x11 */
    } open;
    struct {
        int file;                           /* 0x00 */
        void *buffer;                       /* 0x04 */
        int size;                           /* 0x08 */
        unsigned char field_0C;             /* 0x0C */
        int field_10;                       /* 0x10 */
        unsigned char field_14;             /* 0x14 */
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
    char folderName[0x3CF];                 /* 0x31D */
    int checkValue;                         /* 0x6EC */
} MemCardManager;

extern void AddTask__14MemCardManageri(MemCardManager *self, int id);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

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

int JobStartMemCardNewGameCheck__14MemCardManager(MemCardManager *self)
{
    MemCardTaskArgs *args;

    if (self->idle == 0) {
        return 0;
    }

    AddTask__14MemCardManageri(self, 1);
    args = LastTaskArgs(self);
    args->card.port = 0;
    args->card.checkFormat = 0;

    AddTask__14MemCardManageri(self, 13);
    args = LastTaskArgs(self);
    args->dir.isFolder = 1;
    args->dir.port = 0;
    args->dir.name = self->folderName;

    AddTask__14MemCardManageri(self, 13);
    args = LastTaskArgs(self);
    args->dir.isIconSys = 1;
    args->dir.port = 0;
    args->dir.name = GetIconSysFileName__14MemCardManager();

    AddTask__14MemCardManageri(self, 13);
    args = LastTaskArgs(self);
    args->dir.isCheckFile = 1;
    args->dir.port = 0;
    args->dir.name = GetCorruptionDetectionFileName__14MemCardManager();

    AddTask__14MemCardManageri(self, 2);
    args = LastTaskArgs(self);
    args->open.name = GetCorruptionDetectionFileName__14MemCardManager();
    args->open.flags = 1;
    args->open.field_0C = -1;
    args->open.field_10 = 1;
    args->open.port = 0;
    args->open.field_11 = 1;

    AddTask__14MemCardManageri(self, 5);
    args = LastTaskArgs(self);
    args->read.buffer = &self->checkValue;
    args->read.field_0C = 1;
    args->read.file = -1;
    args->read.field_14 = 1;
    args->read.size = 4;
    args->read.field_10 = 0;

    AddTask__14MemCardManageri(self, 3);
    args = LastTaskArgs(self);
    args->close.file = -1;

    if (self->taskCount <= 0) {
        return 0;
    }
    return StartFirstTask(self);
}
