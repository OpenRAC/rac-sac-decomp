/* ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls every registered callback of the heap with the given reason.
 */

typedef struct ApePs2MemHeapCB {
    void (*func)(void *data, int reason);   /* 0x00 */
    void *data;                             /* 0x04 */
} ApePs2MemHeapCB;

typedef struct ApePs2MemHeap {
    void *base;                 /* 0x00 */
    unsigned int size;          /* 0x04 */
    void *mspace;               /* 0x08 */
    unsigned char unk_0C;       /* 0x0C */
    unsigned char numCallbacks; /* 0x0D */
    unsigned char unk_0E;       /* 0x0E */
    ApePs2MemHeapCB cbs[1];     /* 0x10 */
} ApePs2MemHeap;

void ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(ApePs2MemHeap *self, int reason)
{
    ApePs2MemHeapCB *cb = self->cbs;
    unsigned int i;

    for (i = 0; i < self->numCallbacks; i++, cb++) {
        if (cb->func != 0) {
            cb->func(cb->data, reason);
        }
    }
}
