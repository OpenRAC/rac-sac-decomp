/* _$_15ApeStringBuffer -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the string buffer: frees the character storage (and
 * clears the buffer state) and, when in_charge is set, frees the object.
 */

typedef struct ApeStringBuffer {
    char *data;                 /* 0x00 */
    char pad_04[4];             /* 0x04 */
    unsigned int field_08;      /* 0x08 */
    char pad_0C[0x08];          /* 0x0C */
    unsigned char flags;        /* 0x14 */
} ApeStringBuffer;

extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void _$_15ApeStringBuffer(ApeStringBuffer *self, int in_charge)
{
    if (self->data != 0) {
        self->field_08 = 0;
        if (self->flags == 0) {
            _Free__6ApeMemPv10ApeMemPool(self->data, 0);
        } else {
            _Free__6ApeMemPv10ApeMemPool(self->data, 1);
        }
        self->data = 0;
    }
    if (in_charge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
