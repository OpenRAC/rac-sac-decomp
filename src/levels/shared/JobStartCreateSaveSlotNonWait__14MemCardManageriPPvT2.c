/* JobStartCreateSaveSlotNonWait__14MemCardManageriPPvT2 -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the current game into a save slot and queues the tasks that write the
 * save file: header, slot data and checksum. Starts the first task and tells
 * whether the job is under way.
 */

typedef struct tm {
    int field[9];                   /* 0x00 */
} tm;

/* The game data kept in one save slot. */
typedef struct SaveSlotData {
    char pad_00000[0xECC];
    int level;                      /* 0x00ECC */
    int nextLevel;                  /* 0x00ED0: -1 when there is none */
    char pad_00ED4[0x1AC0C];
} SaveSlotData;

typedef struct SaveSlotInfo {
    tm time;                        /* 0x00 */
    int offset;                     /* 0x24: place of the slot's data in the file */
} SaveSlotInfo;

typedef struct MCSaveFileHeader {
    unsigned int unk_00;            /* 0x00 */
    SaveSlotInfo slots[4];          /* 0x04 */
    int checksum;                   /* 0xA4 */
    unsigned int unk_A8;            /* 0xA8 */
} MCSaveFileHeader;

typedef struct McpGlobals {
    char pad_000[0x3E0];
    SaveSlotData save;              /* 0x3E0 */
} McpGlobals;

typedef struct MCEntry {
    unsigned char used;             /* 0x00 */
    tm *time;                       /* 0x04 */
    SaveSlotData *data;             /* 0x08 */
    void *texture;            /* 0x0C */
} MCEntry;

/* What a task is given: the request of a card check, the file to open, a block
 * to write, or the file to close. A handle of -1 is filled in once the file is
 * open. */
typedef union MemCardTaskArgs {
    struct {
        int port;                           /* 0x00 */
        unsigned char checkFormat;          /* 0x04 */
        unsigned char unk_05;               /* 0x05 */
    } card;
    struct {
        int port;                           /* 0x00 */
        const char *name;                   /* 0x04 */
        int mode;                           /* 0x08 */
        int file;                           /* 0x0C */
        unsigned char unk_10;               /* 0x10 */
        unsigned char unk_11;               /* 0x11 */
    } open;
    struct {
        int file;                           /* 0x00 */
        void *buffer;                       /* 0x04 */
        int size;                           /* 0x08 */
    } write;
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
    char pad_000[0x24];
    MCEntry entry[4];                       /* 0x024 */
    char pad_064[0x90];
    MemCardTaskRec tasks[8];                /* 0x0F4 */
    int taskCount;                          /* 0x314 */
    int taskIndex;                          /* 0x318 */
    unsigned char idle;                     /* 0x31C */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *ptr;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern McpGlobals g_McpGlobals;

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void);
extern void GetSystemTime__14MemCardManagerR2tm(tm *time);
extern const char *GetSaveFileName__14MemCardManager(void);
extern void SetJobError__14MemCardManagerPCc(MemCardManager *self, const char *message);
extern void AddTask__14MemCardManageri(MemCardManager *self, int id);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

/* Brings the game data up to date and copies it into a slot. */
static __inline__ void StoreGameData(SaveSlotData *data)
{
    unsigned int size = sizeof(SaveSlotData);

    GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv();
    memcpy(data, &g_McpGlobals.save, size);
}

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

int JobStartCreateSaveSlotNonWait__14MemCardManageriPPvT2(MemCardManager *self, int slot,
                                                          MCSaveFileHeader **header, SaveSlotData **saves)
{
    MemCardTaskArgs *args;
    MCSaveFileHeader *head;
    SaveSlotData *data;

    if (!self->idle)
        return 0;
    if (slot < 0 || slot >= 4) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    head = *header;
    data = &(*saves)[slot];
    StoreGameData(data);
    switch (slot) {
    case 0:
        head->slots[0].offset = sizeof(MCSaveFileHeader);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[0].time);
        self->entry[0].time = &head->slots[0].time;
        break;
    case 1:
        head->slots[1].offset = sizeof(MCSaveFileHeader) + sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[1].time);
        self->entry[1].time = &head->slots[1].time;
        break;
    case 2:
        head->slots[2].offset = sizeof(MCSaveFileHeader) + 2 * sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[2].time);
        self->entry[2].time = &head->slots[2].time;
        break;
    case 3:
        head->slots[3].offset = sizeof(MCSaveFileHeader) + 3 * sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[3].time);
        self->entry[3].time = &head->slots[3].time;
        break;
    }
    if (data->level == 0) {
        data->level = 1;
    } else if (data->nextLevel != -1) {
        data->level = data->nextLevel;
        data->nextLevel = -1;
    }
    self->entry[slot].data = data;
    head->checksum++;

    AddTask__14MemCardManageri(self, 1);
    args = LastTaskArgs(self);
    args->card.port = 0;
    args->card.unk_05 = 1;

    AddTask__14MemCardManageri(self, 2);
    args = LastTaskArgs(self);
    args->open.name = GetSaveFileName__14MemCardManager();
    args->open.file = -1;
    args->open.port = 0;
    args->open.mode = 0x200;
    args->open.unk_11 = 1;

    AddTask__14MemCardManageri(self, 6);
    args = LastTaskArgs(self);
    args->write.buffer = head;
    args->write.file = -1;
    args->write.size = sizeof(MCSaveFileHeader);

    AddTask__14MemCardManageri(self, 6);
    args = LastTaskArgs(self);
    args->write.buffer = *saves;
    args->write.size = 4 * sizeof(SaveSlotData);
    args->write.file = -1;

    AddTask__14MemCardManageri(self, 6);
    args = LastTaskArgs(self);
    args->write.buffer = &head->checksum;
    args->write.size = sizeof(head->checksum);
    args->write.file = -1;

    AddTask__14MemCardManageri(self, 3);
    args = LastTaskArgs(self);
    args->close.file = -1;

    if (self->taskCount <= 0) {
        return 0;
    }
    return StartFirstTask(self);
}
