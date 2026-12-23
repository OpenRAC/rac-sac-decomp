/* OnStartReadFile__14MemCardManagerPv -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback that starts reading from an open memory card file and, when the
 * request is synchronous, finishes it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OnStartOpenFile__14MemCardManagerPv.c.
 */

struct MemCardManager;

/* Task records are 0x44 bytes apart from 0xF4; the first word of each record
 * is a pointer to the task object. */
typedef struct MemCardTaskRec {
    void *obj;                              /* 0x00 */
    unsigned char pad_04[0x40];             /* 0x04 */
} MemCardTaskRec;

struct MemCardManager {
    unsigned char pad_000[0xF4];
    MemCardTaskRec tasks[8];                /* 0x0F4 */
    int task_count;                         /* 0x314 */
    int task_index;                         /* 0x318 */
};

typedef struct MemCardReadReq {
    int file;                               /* 0x00 */
    void *buffer;                           /* 0x04 */
    int size;                               /* 0x08 */
    unsigned char pad_0C[0x9];              /* 0x0C */
    unsigned char sync;                     /* 0x15 */
} MemCardReadReq;

extern struct MemCardManager *_14MemCardManager$s_singletonInstance;

extern int sceMcRead(int fd, void *buf, int size);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int SetTaskError__14MemCardManagerPCciiii(struct MemCardManager *self,
                                                 const char *msg, int a, int b,
                                                 int c, int d);
extern int OnFinishReadFile__14MemCardManageriPv(int result, void *req);

/* Records an error for the task in progress. */
static __inline__ int TaskError(struct MemCardManager *self, int error)
{
    return SetTaskError__14MemCardManagerPCciiii(self, 0, *(int *)self->tasks[self->task_index].obj, error,
        self->task_index, self->task_count);
}

int OnStartReadFile__14MemCardManagerPv(void *data)
{
    MemCardReadReq *req = (MemCardReadReq *)data;
    int cmd;
    int out;
    int result;

    if (req->file < 0) {
        TaskError(_14MemCardManager$s_singletonInstance, 0);
        return 0;
    }
    result = sceMcRead(req->file, req->buffer, req->size);
    if (result < 0) {
        TaskError(_14MemCardManager$s_singletonInstance, result);
        return 0;
    }
    if (req->sync) {
        sceMcSync(0, &cmd, &out);
        return OnFinishReadFile__14MemCardManageriPv(out, req);
    }
    return 1;
}
