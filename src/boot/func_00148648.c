/* func_00148648 -- 48 bytes.
 *
 * A function of the boot executable at 0x00148648; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes the address of the part at offset 0x1C of an object, or null, and
 * adds the object's word at offset 0xCC to element 14 of the counters.
 * Returns 0. The original reads that word even when the address is null.
 */

typedef struct Object {
    char pad_00[0x1C];
    struct Object *owner; /* 0x1C */
    char pad_20[0xAC];
    int field_CC; /* 0xCC */
} Object;

extern void func_001494C8(int *values, int index, int delta);

int func_00148648(char *part, int *values)
{
    Object *self = part ? (Object *)(part - 0x1C) : 0;
    func_001494C8(values, 14, self->field_CC);
    return 0;
}
