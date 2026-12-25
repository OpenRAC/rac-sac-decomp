/* OnCbFunctionFinished__14MemCardManagerii -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the finish handler of the current memory card task, then starts the next task of the queue
 * or empties the queue after the last one. A handler that fails is reported as a task failure.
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

extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

void OnCbFunctionFinished__14MemCardManagerii(MemCardManager *self, int event, int result)
{
    if (self->tasks[self->currentTask].desc && self->tasks[self->currentTask].desc->finish && !self->tasks[self->currentTask].desc->finish(result, self->tasks[self->currentTask].data)) {
        OnTaskFailed__14MemCardManager(self);
        return;
    }
    self->currentTask++;
    if (self->currentTask >= self->taskCount) {
        self->taskCount = 0;
        self->currentTask = 0;
        self->idle = 1;
        return;
    }
    if (!self->tasks[self->currentTask].desc->start(self->tasks[self->currentTask].data)) {
        OnTaskFailed__14MemCardManager(self);
    } else {
        self->idle = 0;
    }
}
