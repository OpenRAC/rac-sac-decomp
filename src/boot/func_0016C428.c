/* func_0016C428 -- 52 bytes.
 *
 * A function of the boot executable at 0x0016C428; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the number of the first block, at 0x8 of the argument, times the block
 * length at 0x254 of the object D_001B8104 points to, or 0 when either is
 * missing.
 */

typedef struct {
    char pad_000[0x108];
    char pool[0x14C];  /* 0x108 */
    int blockLength;   /* 0x254 */
} Object;

extern Object *D_001B8104;

typedef struct {
    char pad_0[0x8];
    int firstBlock;    /* 0x8 */
} Block;

int func_0016C428(Block *block)
{
    if (!block)
        return 0;
    if (!D_001B8104)
        return 0;
    return block->firstBlock * D_001B8104->blockLength;
}
