/* func_00152AB8 -- 64 bytes.
 *
 * A function of the boot executable at 0x00152AB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Has func_0016A1F0 look up an entry in the list of the voice by name and
 * index. Returns 37 without a destination and 75 when there is no voice or no
 * list.
 */

typedef struct Voice {
    char pad_00[0xF8];
    void *field_F8;
} Voice;

typedef struct Object {
    char pad_00[0x3C];
    Voice *voice;   /* 0x3C */
} Object;

extern int func_0016A1F0(void *list, const char *name, int index, void *record);

int func_00152AB8(Object *self, const char *name, int index, void *record)
{
    if (!record) return 37;
    if (!self->voice || !self->voice->field_F8) return 75;
    return func_0016A1F0(self->voice->field_F8, name, index, record);
}
