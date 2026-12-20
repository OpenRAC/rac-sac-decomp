/* Free__9AgxBuffer -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the buffer's memory unless it is marked as externally owned.
 */

typedef struct AgxBuffer {
    void *data;                 /* 0x00 */
    unsigned int : 31;          /* 0x04 */
    unsigned int external : 1;
} AgxBuffer;

extern void apePs2MemFree__FPv10ApeMemPool(void *data, int pool);

void Free__9AgxBuffer(AgxBuffer *self)
{
    if (self->data && !self->external) {
        apePs2MemFree__FPv10ApeMemPool(self->data, 0);
        self->data = 0;
    }
}
