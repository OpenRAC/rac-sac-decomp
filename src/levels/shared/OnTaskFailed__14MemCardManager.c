/* OnTaskFailed__14MemCardManager -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the current memory card job after a failed task: the task's own failure handler runs when it
 * has one, otherwise the task queue is emptied.
 */

typedef struct MemCardTaskDesc {
    int type;                               /* 0x00 */
    int (*start)(void *data);               /* 0x04 */
    int (*run)(int result, void *data);     /* 0x08 */
    int (*finish)(int result, void *data);  /* 0x0C */
    void (*fail)(void *data);               /* 0x10 */
} MemCardTaskDesc;

typedef struct MemCardTaskRec {
    MemCardTaskDesc *desc;                  /* 0x00 */
    char data[0x40];                        /* 0x04 */
} MemCardTaskRec;

typedef struct MemCardManager {
    char pad_000[0xF4];
    MemCardTaskRec tasks[8];                /* 0x0F4 */
    int taskCount;                          /* 0x314 */
    int currentTask;                        /* 0x318 */
    unsigned char idle;                     /* 0x31C */
} MemCardManager;

void OnTaskFailed__14MemCardManager(MemCardManager *self)
{
    if (self->tasks[self->currentTask].desc && self->tasks[self->currentTask].desc->fail) {
        self->tasks[self->currentTask].desc->fail(self->tasks[self->currentTask].data);
    } else {
        self->taskCount = 0;
        self->currentTask = 0;
        self->idle = 1;
    }
}
