/* OnCbFunctionRunning__14MemCardManagerii -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the callback of the current memory card task on the task's data and
 * reports a failed task when the callback returns zero.
 */

typedef struct MemCardTaskDesc {
    int unk_00;                      /* 0x00 */
    int unk_04;                      /* 0x04 */
    int (*run)(int arg, void *data); /* 0x08 */
} MemCardTaskDesc;

typedef struct MemCardTaskRec {
    MemCardTaskDesc *desc;           /* 0x00 */
    char data[0x40];                 /* 0x04 */
} MemCardTaskRec;

typedef struct MemCardManager {
    char pad_00[0xF4];               /* 0x000 */
    MemCardTaskRec tasks[8];         /* 0x0F4 */
    int field_314;                   /* 0x314 */
    int current;                     /* 0x318 */
} MemCardManager;

extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

void OnCbFunctionRunning__14MemCardManagerii(MemCardManager *self, int event, int arg)
{
    if (self->tasks[self->current].desc->run != 0) {
        if (self->tasks[self->current].desc->run(arg, self->tasks[self->current].data) == 0) {
            OnTaskFailed__14MemCardManager(self);
        }
    }
}
