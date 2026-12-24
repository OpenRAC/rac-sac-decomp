/* func_00163DB8 -- 168 bytes.
 *
 * A function of the boot executable at 0x00163DB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gets the position of a stream. For unit 8 the position is first set to that of
 * the file, relative to the start offset. The position callback is then called if
 * there is one (79 without) and the unit is supported (25 if not). As in the
 * original, func_00169620 is called even when the stream has no file.
 */

typedef struct File File;

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x20];
    unsigned int unitMask;                   /* 0x54 */
    char pad_58[0x14];
    int (*getPosition)(PluginState *plugin, unsigned int *position, unsigned int unit); /* 0x6C */
    char pad_70[0x48];
    unsigned int startOffset;                /* 0xB8 */
    char pad_BC[0x40];
    File *file;                              /* 0xFC */
} Stream;

extern int func_00169620(File *file, unsigned int *position);

int func_00163DB8(Stream *self, unsigned int *position, unsigned int unit)
{
    int result;

    if (unit == 8) {
        if (self->file == 0) {
            *position = 0;
        }
        result = func_00169620(self->file, position);
        if (result != 0) {
            *position = 0;
            return result;
        }
        *position -= self->startOffset;
    }
    if (self->getPosition == 0) {
        return 79;
    }
    if (!(unit & self->unitMask)) {
        return 25;
    }
    return self->getPosition(&self->plugin, position, unit);
}
