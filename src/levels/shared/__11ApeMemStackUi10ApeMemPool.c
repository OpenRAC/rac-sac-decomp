/* __11ApeMemStackUi10ApeMemPool -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the memory stack: clears the stack state, records the
 * size and pool, allocates the stack and, for pool 3, registers the
 * volatile-heap callback.
 */

typedef struct ApeMemStack {
    unsigned int field_00;      /* 0x00 */
    unsigned int field_04;      /* 0x04 */
    unsigned int field_08;      /* 0x08 */
    unsigned int size;          /* 0x0C */
    unsigned int pool;          /* 0x10 */
} ApeMemStack;

extern void AllocStack__11ApeMemStack(ApeMemStack *self);
extern void *apePs2MemGetVolatileHeap__Fv(void);
extern void VolatileCB__11ApeMemStackPv14ApeMemCBReason(void);
extern void RegisterCB__13ApePs2MemHeapPFPv14ApeMemCBReason_vPv(void *heap, void *cb, void *arg);

ApeMemStack *__11ApeMemStackUi10ApeMemPool(ApeMemStack *self, unsigned int size, unsigned int pool)
{
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->pool = pool;
    self->size = size;
    AllocStack__11ApeMemStack(self);
    if (pool == 3) {
        void *heap = apePs2MemGetVolatileHeap__Fv();
        RegisterCB__13ApePs2MemHeapPFPv14ApeMemCBReason_vPv(heap, VolatileCB__11ApeMemStackPv14ApeMemCBReason, self);
    }
    return self;
}
