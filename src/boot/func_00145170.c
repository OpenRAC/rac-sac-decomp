/* func_00145170 -- 28 bytes.
 *
 * A function of the boot executable at 0x00145170; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the callback at offset 0x1B4 of a channel. Returns 36 when the channel
 * has no voice, otherwise 0.
 */

typedef struct Channel {
    char pad_00[0x34];
    void *reals[16];
    char pad_74[0x140];
    void *callback;
} Channel;

int func_00145170(Channel *self, void *callback)
{
    if (!self->reals[0]) return 36;
    self->callback = callback;
    return 0;
}
