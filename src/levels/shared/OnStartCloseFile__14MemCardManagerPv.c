/* OnStartCloseFile__14MemCardManagerPv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts to close a memory card file. A request that must be immediate waits for the card and hands
 * the result to the finish handler. A bad handle or a refused call is recorded as a task error.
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

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

typedef struct MemCardCloseReq {
    int fd;                                 /* 0x00 */
    unsigned char sync;                     /* 0x04 */
} MemCardCloseReq;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int type, int result, int task, int count);
extern int sceMcClose(int fd);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int OnFinishCloseFile__14MemCardManageriPv(int result, void *data);

/* Records a failure of the current task. */
static __inline__ int TaskError(MemCardManager *mgr, int result)
{
    SetTaskError__14MemCardManagerPCciiii(mgr, 0, mgr->tasks[mgr->currentTask].desc->type, result, mgr->currentTask, mgr->taskCount);
    return 0;
}

int OnStartCloseFile__14MemCardManagerPv(void *data)
{
    MemCardCloseReq *req = data;
    int cmd;
    int out;
    int result;

    if (req->fd < 0) {
        return TaskError(_14MemCardManager$s_singletonInstance.instance, 0);
    }
    result = sceMcClose(req->fd);
    if (result < 0) {
        return TaskError(_14MemCardManager$s_singletonInstance.instance, result);
    }
    if (req->sync) {
        sceMcSync(0, &cmd, &out);
        return OnFinishCloseFile__14MemCardManageriPv(out, req);
    }
    return 1;
}
