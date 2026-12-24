/* func_00163D38 -- 124 bytes.
 *
 * A function of the boot executable at 0x00163D38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gets the length of a stream. For unit 8 it is read from the record of the
 * current index; for any other unit the length callback is used, and without one
 * the length is 0 and the result 79.
 */

typedef struct Record {
    char name[0x100];
    int unk_100[3];
    unsigned int length; /* 0x10C */
    int unk_110[6];
} Record;

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0x30];
    int (*getLength)(PluginState *plugin, unsigned int *length); /* 0x64 */
    char pad_68[0xC];
    int (*getRecord)(PluginState *plugin, int index, Record *record); /* 0x74 */
    char pad_78[0x4C];
    int recordIndex;                         /* 0xC4 */
} Stream;

int func_00163D38(Stream *self, unsigned int *length, unsigned int unit)
{
    Record record;
    int result;

    if (unit == 8) {
        result = self->getRecord(&self->plugin, self->recordIndex, &record);
        if (result != 0) {
            return result;
        }
        *length = record.length;
        return 0;
    }
    if (self->getLength != 0) {
        result = self->getLength(&self->plugin, length);
    } else {
        *length = 0;
        result = 79;
    }
    return result;
}
