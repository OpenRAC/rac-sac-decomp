/* func_00163B00 -- 88 bytes.
 *
 * A function of the boot executable at 0x00163B00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears field 0xE8 and the buffer, if there is one, then calls the callback at
 * 0x98 with the address of the plugin part of the stream and returns its result,
 * or returns 0 if there is no callback.
 */

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x64];
    int (*callback_98)(PluginState *plugin); /* 0x98 */
    char pad_9C[0x3C];
    void *buffer;                            /* 0xD8 */
    char pad_DC[0x8];
    unsigned int bufferSize;                 /* 0xE4 */
    int field_E8;                            /* 0xE8 */
} Stream;

extern void *func_001848AC(void *dst, int value, unsigned int size);

int func_00163B00(Stream *self)
{
    int result;

    self->field_E8 = 0;
    if (self->buffer != 0) {
        func_001848AC(self->buffer, 0, self->bufferSize);
    }
    if (self->callback_98 == 0) {
        result = 0;
    } else {
        result = self->callback_98(&self->plugin);
    }
    return result;
}
