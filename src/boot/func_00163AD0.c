/* func_00163AD0 -- 48 bytes.
 *
 * A function of the boot executable at 0x00163AD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the callback at 0x9C with the address of the plugin part of the stream
 * and returns its result, or returns 44 if there is no callback.
 */

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x68];
    int (*callback_9C)(PluginState *plugin); /* 0x9C */
} Stream;

int func_00163AD0(Stream *self)
{
    int result;

    if (self->callback_9C == 0) {
        result = 44;
    } else {
        result = self->callback_9C(&self->plugin);
    }
    return result;
}
