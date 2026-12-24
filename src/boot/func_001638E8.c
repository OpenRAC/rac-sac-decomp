/* func_001638E8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001638E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes the address of the plugin part of a stream, finds the stream it belongs
 * to (a null address stays null) and calls func_00163E60 with it, the next five
 * arguments unchanged, and whether the last argument equals 1.
 */

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
} Stream;

/* Returns the stream that contains a plugin state. */
static __inline__ Stream *GetStream(PluginState *plugin)
{
    return plugin != 0 ? (Stream *)((char *)plugin - 0x1C) : 0;
}

extern int func_00163E60(Stream *self, int type, const char *name, const void *data, unsigned int size, int dataType, int isUnique);

int func_001638E8(PluginState *plugin, int type, const char *name, const void *data, unsigned int size, int dataType, int mode)
{
    return func_00163E60(GetStream(plugin), type, name, data, size, dataType, mode == 1);
}
