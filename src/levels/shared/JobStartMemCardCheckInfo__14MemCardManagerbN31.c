/* JobStartMemCardCheckInfo__14MemCardManagerbN31 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the tasks that check a memory card, the card query and the look for the
 * save file, and starts the first one. Returns 1 when it started.
 */

typedef struct MemCardTaskType {
    int id;                             /* 0x00 */
    int (*start)(void *arg);            /* 0x04 */
} MemCardTaskType;

typedef struct MemCardTaskArg {
    int fileId;                         /* 0x00 */
    union {
        unsigned char presenceOnly;     /* 0x04 */
        const char *path;               /* 0x04 */
    } u;
    unsigned char field_08;             /* 0x08 */
    char pad_09[0x0B - 0x09];
    unsigned char field_0B;             /* 0x0B */
    char pad_0C[0x40 - 0x0C];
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

extern void AddTask__14MemCardManageri(MemCardManager *self, int type);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);
extern const char *GetSaveFilePath__14MemCardManager(void);

static __inline__ MemCardTask *LastTask(MemCardManager *self)
{
    return &self->tasks[self->numTasks - 1];
}

static __inline__ int StartFirstTask(MemCardManager *self)
{
    if (self->numTasks <= 0) {
        return 0;
    }
    if (self->tasks[0].type->start(&self->tasks[0].arg)) {
        return 1;
    }
    OnTaskFailed__14MemCardManager(self);
    return 0;
}

int JobStartMemCardCheckInfo__14MemCardManagerbN31(MemCardManager *self, int checkCard, int cardOnly, int unused_3, int unused_4)
{
    if (!self->field_31C) {
        return 0;
    }
    if (checkCard) {
        AddTask__14MemCardManageri(self, 1);
        LastTask(self)->arg.fileId = 0;
        LastTask(self)->arg.u.presenceOnly = cardOnly;
    }
    if (!cardOnly) {
        MemCardTaskArg *arg;

        AddTask__14MemCardManageri(self, 13);
        arg = &LastTask(self)->arg;
        arg->field_08 = 1;
        arg->field_0B = 0;
        arg->fileId = 0;
        arg->u.path = GetSaveFilePath__14MemCardManager();
    }
    return StartFirstTask(self);
}
