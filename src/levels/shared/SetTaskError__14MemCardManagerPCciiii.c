/* SetTaskError__14MemCardManagerPCciiii -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the error flag and records which task failed: its kind, its result, its
 * place in the queue and the length of the queue. The message is not kept.
 */

typedef struct MemCardManager {
    char pad_00[0xE0];
    unsigned char failed;           /* 0xE0 */
    int errorTask;                  /* 0xE4 */
    int errorResult;                /* 0xE8 */
    int errorIndex;                 /* 0xEC */
    int errorCount;                 /* 0xF0 */
} MemCardManager;

void SetTaskError__14MemCardManagerPCciiii(MemCardManager *self, const char *message, int task,
                                           int result, int index, int count)
{
    self->failed = 1;
    self->errorTask = task;
    self->errorIndex = index;
    self->errorResult = result;
    self->errorCount = count;
}
