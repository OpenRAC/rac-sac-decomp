/* AcquireControl__13ApePs2MemHeap -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the heap as controlled and tells the registered callbacks about it.
 */

typedef struct ApePs2MemHeap {
    char pad_00[0x0E];
    unsigned char controlled;   /* 0x0E */
} ApePs2MemHeap;

extern void ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(ApePs2MemHeap *self, int reason);

void AcquireControl__13ApePs2MemHeap(ApePs2MemHeap *self)
{
    self->controlled = 1;
    ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(self, 0);
}
