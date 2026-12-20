/* RegisterCB__13ApePs2MemHeapPFPv14ApeMemCBReason_vPv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a callback and its user pointer to the heap's callback table and
 * bumps the entry count.
 */

typedef struct ApePs2MemHeapCB {
    void (*fn)(void *, int);    /* 0x00 within entry */
    void *data;                 /* 0x04 within entry */
} ApePs2MemHeapCB;

typedef struct ApePs2MemHeap {
    char pad_00[0x0D];
    unsigned char count;        /* 0x0D */
    char pad_0E[0x02];
    ApePs2MemHeapCB cbs[1];     /* 0x10, stride 8 */
} ApePs2MemHeap;

void RegisterCB__13ApePs2MemHeapPFPv14ApeMemCBReason_vPv(
    ApePs2MemHeap *self,
    void (*cb)(void *, int),
    void *data)
{
    self->cbs[self->count].fn = cb;
    self->cbs[self->count].data = data;
    self->count++;
}
