/* func_00145150 -- 28 bytes.
 *
 * A function of the boot executable at 0x00145150; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x20 of a channel. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Channel {
    char pad_00[0x20];
    int unk_20;
} Channel;

int func_00145150(Channel *self, int *value)
{
    if (!value) return 37;
    *value = self->unk_20;
    return 0;
}
