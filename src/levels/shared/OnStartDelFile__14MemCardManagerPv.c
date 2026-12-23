/* OnStartDelFile__14MemCardManagerPv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a memory card file deletion for the request passed in, and on
 * success, when the request is synchronous, waits for the card and hands the
 * result to the finish handler.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OnStartOpenFile__14MemCardManagerPv.c.
 */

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

typedef struct MemCardDelReq {
    const char *name;                         /* 0x00 */
    int port;                                 /* 0x04 */
    int unk_08;                               /* 0x08 */
    int sync;                                 /* 0x0C */
} MemCardDelReq;

extern struct MemCardManager *_14MemCardManager$s_singletonInstance;

extern int sceMcDelete(int port, int slot, const char *name);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void SetTaskError__14MemCardManagerPCciiii(struct MemCardManager *self,
                                                   const char *msg, int a, int b,
                                                   int c, int d);
extern int OnFinishDelFile__14MemCardManageriPv(int result, void *req);

int OnStartDelFile__14MemCardManagerPv(void *data)
{
    MemCardDelReq *req = (MemCardDelReq *)data;
    struct MemCardManager *mgr;
    int cmd;
    int out;
    int result;

    result = sceMcDelete(req->port, 0, req->name);
    if (result < 0) {
        mgr = _14MemCardManager$s_singletonInstance;
        SetTaskError__14MemCardManagerPCciiii(mgr, 0,
            *(int *)mgr->tasks[mgr->task_index].obj,
            result, mgr->task_index, mgr->task_count);
        return 0;
    }
    if (req->sync != 0) {
        sceMcSync(0, &cmd, &out);
        return OnFinishDelFile__14MemCardManageriPv(out, req);
    }
    return 1;
}
