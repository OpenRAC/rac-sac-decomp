/* ReleaseControl__13ApePs2MemHeap -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the heap's control flag and notifies the registered callbacks with
 * reason 1.
 */

typedef struct ApePs2MemHeap {
    char pad_00[0xE];
    unsigned char hasControl;       /* 0x0E */
} ApePs2MemHeap;

extern void ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(ApePs2MemHeap *self, int reason);

void ReleaseControl__13ApePs2MemHeap(ApePs2MemHeap *self)
{
    self->hasControl = 0;
    ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(self, 1);
}
