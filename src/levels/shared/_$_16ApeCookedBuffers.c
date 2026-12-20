/* _$_16ApeCookedBuffers -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: frees the buffer at offset 8, runs the element destructor
 * over the 12-byte cooked-buffer records (highest first), and frees the
 * object itself when the in-charge flag's low bit is set.
 */

typedef struct ApeCookedBuffer {
    char pad_00[12];
} ApeCookedBuffer;

typedef struct {
    char pad_00[8];
    void *buf08;                /* 0x08 */
} ApeCookedBuffers;

extern void apePs2MemFree__FPv10ApeMemPool(void *p, int pool);
extern void _$_15ApeCookedBuffer(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *p, int pool);

void _$_16ApeCookedBuffers(ApeCookedBuffers *self, int in_charge)
{
    ApeCookedBuffer *rec;

    if (self->buf08)
        apePs2MemFree__FPv10ApeMemPool(self->buf08, 0);
    if (self) {
        for (rec = (ApeCookedBuffer *)((char *)self + 0x30); (ApeCookedBuffer *)self != rec; ) {
            rec--;
            _$_15ApeCookedBuffer(rec, 0);
        }
    }
    if (in_charge & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
