/* OnStartOpenFile__14MemCardManagerPv -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback that starts a memory card file open and, when the request is synchronous, finishes it.
 */

struct MemCardManager;

/* Task records are 0x44 bytes apart from 0xF4; the first word of each record
 * is a pointer to the task object. */
typedef struct MemCardTaskRec {
    void *obj;                                /* 0x00 */
    unsigned char pad_04[0x40];               /* 0x04 */
} MemCardTaskRec;

struct MemCardManager {
    unsigned char pad_000[0xF4];
    MemCardTaskRec tasks[8];                  /* 0x0F4 */
    int task_count;                           /* 0x314 */
    int task_index;                           /* 0x318 */
};

extern struct MemCardManager *_14MemCardManager$s_singletonInstance;

extern int sceMcMkdir(int port, int slot, const char *name);
extern int sceMcOpen(int port, int slot, const char *name, int flags);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void SetTaskError__14MemCardManagerPCciiii(struct MemCardManager *self,
                                                   const char *msg, int a, int b,
                                                   int c, int d);
extern void AddTask__14MemCardManageri(struct MemCardManager *self, int n);
extern void OnTaskFailed__14MemCardManager(struct MemCardManager *self);
extern int OnFinishMkDir__14MemCardManageriPv(int result, void *req);
extern int OnFinishOpenFile__14MemCardManageriPv(int result, void *req);

typedef struct MemCardOpenReq {
    int port;                                 /* 0x00 */
    const char *name;                         /* 0x04 */
    int flags;                                /* 0x08 */
    unsigned char pad_0C[0x6];                /* 0x0C */
    unsigned char sync;                       /* 0x12 */
} MemCardOpenReq;

int OnStartOpenFile__14MemCardManagerPv(void *data)
{
    MemCardOpenReq *req = (MemCardOpenReq *)data;
    struct MemCardManager *mgr;
    int cmd;
    int result;
    int out;

    result = sceMcOpen(req->port, 0, req->name, req->flags);
    if (result < 0) {
        mgr = _14MemCardManager$s_singletonInstance;
        SetTaskError__14MemCardManagerPCciiii(mgr, 0,
            *(int *)mgr->tasks[mgr->task_index].obj,
            result, mgr->task_index, mgr->task_count);
        return 0;
    }
    if (req->sync) {
        sceMcSync(0, &cmd, &out);
        return OnFinishOpenFile__14MemCardManageriPv(out, req);
    }
    return 1;
}
