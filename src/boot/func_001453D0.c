/* func_001453D0 -- 28 bytes.
 *
 * A function of the boot executable at 0x001453D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x24 of a channel. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Channel {
    char pad_00[0x24];
    int unk_24;
} Channel;

int func_001453D0(Channel *self, int *value)
{
    if (!value) return 37;
    *value = self->unk_24;
    return 0;
}
