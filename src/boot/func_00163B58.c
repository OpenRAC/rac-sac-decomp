/* func_00163B58 -- 48 bytes.
 *
 * A function of the boot executable at 0x00163B58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the callback at 0xAC with the address of the plugin part of the stream
 * and returns its result, or returns 36 if there is no callback.
 */

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x78];
    int (*callback_AC)(PluginState *plugin); /* 0xAC */
} Stream;

int func_00163B58(Stream *self)
{
    int result;

    if (self->callback_AC == 0) {
        result = 36;
    } else {
        result = self->callback_AC(&self->plugin);
    }
    return result;
}
