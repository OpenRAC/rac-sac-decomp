/* JobStartMemCardUnFormat__14MemCardManageri -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a memory card unformat job for the port when the manager's flag byte is
 * set: two tasks are added, both for that port. The first queued task is then
 * started, and a failed start is reported as a task failure.
 */

typedef struct MemCardTaskType {
    int unk_00;                  /* 0x00 */
    int (*start)(int *params);   /* 0x04 */
} MemCardTaskType;

typedef struct MemCardTask {
    MemCardTaskType *type;       /* 0x00 */
    int port;                    /* 0x04 */
    unsigned char flag;          /* 0x08 */
    unsigned char pad_09[0x3B];
} MemCardTask;

typedef struct MemCardManager {
    unsigned char pad_00[0xB0];  /* 0x00 */
    MemCardTask tasks[9];        /* 0xB0: numbered from 1 */
    int count;                   /* 0x314 */
    unsigned char pad_318[0x4];  /* 0x318 */
    unsigned char flag;          /* 0x31C */
} MemCardManager;

extern void AddTask__14MemCardManageri(MemCardManager *self, int idx);
extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

static __inline__ int StartFirstTask(MemCardManager *self)
{
    if (self->count <= 0) {
        return 0;
    }
    if (self->tasks[1].type->start(&self->tasks[1].port) != 0) {
        return 1;
    }
    OnTaskFailed__14MemCardManager(self);
    return 0;
}

int JobStartMemCardUnFormat__14MemCardManageri(MemCardManager *self, int port)
{
    MemCardTask *task;

    if (self->flag == 0) {
        return 0;
    }
    AddTask__14MemCardManageri(self, 1);
    task = &self->tasks[self->count];
    task->flag = 1;
    task->port = port;
    AddTask__14MemCardManageri(self, 0x11);
    self->tasks[self->count].port = port;
    return StartFirstTask(self);
}
