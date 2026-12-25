/* OnStartChDir__14MemCardManagerPv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a memory card directory change. A request that must be immediate waits for the card; a
 * failure of either step is recorded as a task error and returns 0.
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

typedef struct MemCardChDirReq {
    int port;                               /* 0x00 */
    const char *path;                       /* 0x04 */
    unsigned char sync;                     /* 0x08 */
} MemCardChDirReq;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *msg, int type, int result, int task, int count);
extern int sceMcChdir(int port, int slot, const char *path, char *previous);
extern int sceMcSync(int mode, int *cmd, int *result);

/* Records a failure of the current task. */
static __inline__ int TaskError(MemCardManager *mgr, int result)
{
    SetTaskError__14MemCardManagerPCciiii(mgr, 0, mgr->tasks[mgr->currentTask].desc->type, result, mgr->currentTask, mgr->taskCount);
    return 0;
}

int OnStartChDir__14MemCardManagerPv(void *data)
{
    MemCardChDirReq *req = data;
    int cmd;
    int out;
    int result = sceMcChdir(req->port, 0, req->path, 0);

    if (result < 0) {
        return TaskError(_14MemCardManager$s_singletonInstance.instance, result);
    }
    if (req->sync) {
        if (sceMcSync(0, &cmd, &out) < 0) {
            return TaskError(_14MemCardManager$s_singletonInstance.instance, out);
        }
    }
    return 1;
}
