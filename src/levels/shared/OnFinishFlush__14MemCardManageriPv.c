/* OnFinishFlush__14MemCardManageriPv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when a memory card flush ends. A negative result is reported as a
 * task error; otherwise the value is handed to the next task when that is a
 * task of type 3 or 10.
 */
typedef struct MemCardTaskDesc {
    int type;                        /* 0x00 */
} MemCardTaskDesc;

typedef struct MemCardTaskRec {
    MemCardTaskDesc *desc;           /* 0x00 */
    int value;                       /* 0x04 */
    char pad_08[0x3C];
} MemCardTaskRec;

typedef struct MemCardManager {
    char pad_00[0xF4];
    MemCardTaskRec tasks[8];         /* 0x0F4 */
    int taskCount;                   /* 0x314 */
    int currentTask;                 /* 0x318 */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int a, int b, int c, int d);

static __inline__ MemCardTaskRec *GetNextTask(MemCardManager *self)
{
    if (self->taskCount == 0 || self->currentTask == self->taskCount - 1) {
        return 0;
    }
    return &self->tasks[self->currentTask + 1];
}

int OnFinishFlush__14MemCardManageriPv(int result, void *value)
{
    MemCardTaskRec *next;

    if (result < 0) {
        MemCardManager *manager = _14MemCardManager$s_singletonInstance.instance;

        SetTaskError__14MemCardManagerPCciiii(manager, 0, manager->tasks[manager->currentTask].desc->type,
            result, manager->currentTask, manager->taskCount);
        return 0;
    }
    next = GetNextTask(_14MemCardManager$s_singletonInstance.instance);
    if (next != 0) {
        if (next->desc->type == 3 || next->desc->type == 10) {
            next->value = *(int *)value;
        }
    }
    return 1;
}
