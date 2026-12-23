/* OnFailWriteFile__14MemCardManagerPv -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback for a failed file write: when the file is open, replaces the pending
 * tasks with follow-up task 3 on that file and starts it.
 */

struct MemCardManager;

/* A task as the manager runs it; its callback gets the record's arguments. */
typedef struct MemCardTask {
    int id;                                   /* 0x00 */
    int (*start)(void *data);                 /* 0x04 */
} MemCardTask;

typedef struct MemCardTaskRec {
    MemCardTask *obj;                         /* 0x00 */
    int data[16];                             /* 0x04 */
} MemCardTaskRec;

struct MemCardManager {
    unsigned char pad_000[0xF4];
    MemCardTaskRec tasks[8];                  /* 0x0F4 */
    int task_count;                           /* 0x314 */
    int task_index;                           /* 0x318 */
};

typedef struct MemCardManagerRef {
    struct MemCardManager *ptr;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern void AddTask__14MemCardManageri(struct MemCardManager *self, int n);
extern void OnTaskFailed__14MemCardManager(struct MemCardManager *self);

static __inline__ void ClearTasks(struct MemCardManager *self)
{
    self->task_index = 0;
    self->task_count = 0;
}

static __inline__ MemCardTaskRec *LastTask(struct MemCardManager *self)
{
    return self->tasks + self->task_count - 1;
}

static __inline__ int StartTasks(struct MemCardManager *self)
{
    if (self->task_count <= 0)
        return 0;
    if (self->tasks[0].obj->start(self->tasks[0].data))
        return 1;
    OnTaskFailed__14MemCardManager(self);
    return 0;
}

int OnFailWriteFile__14MemCardManagerPv(void *data)
{
    int *file = (int *)data;

    if (*file < 0)
        return 0;

    ClearTasks(_14MemCardManager$s_singletonInstance.ptr);
    AddTask__14MemCardManageri(_14MemCardManager$s_singletonInstance.ptr, 3);
    LastTask(_14MemCardManager$s_singletonInstance.ptr)->data[0] = *file;
    return StartTasks(_14MemCardManager$s_singletonInstance.ptr);
}
