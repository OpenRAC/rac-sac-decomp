/* func_00152598 -- 160 bytes.
 *
 * A function of the boot executable at 0x00152598; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Hands the two arguments to a routine of the attached object, passes the
 * second one by address to another routine and keeps the value found there in
 * the field at 0x20. The callback at 0x128, if there is one, receives it too.
 * Returns 20 when the attached object's field at 0xFC is zero, otherwise the
 * result of the first routine.
 */

typedef struct Source {
    char pad_00[0xFC];
    int field_FC;           /* 0xFC */
} Source;

typedef struct Stream Stream;

struct Stream {
    char pad_00[0x20];
    unsigned int position;  /* 0x20 */
    char pad_24[0x18];
    Source *source;         /* 0x3C */
    char pad_40[0xE8];
    int (*callback)(Stream *self, int index, unsigned int position, int unit); /* 0x128 */
};

extern int func_00163250(Source *source, int index, unsigned int position, int unit);
extern int func_00163DB8(Source *source, unsigned int *position, unsigned int unit);

int func_00152598(Stream *self, int index, unsigned int position)
{
    unsigned int value;
    int result;

    if (self->source->field_FC == 0) {
        return 20;
    }
    result = func_00163250(self->source, index, position, 2);
    value = position;
    func_00163DB8(self->source, &value, 2);
    self->position = value;
    if (self->callback != 0) {
        self->callback(self, index, value, 2);
    }
    return result;
}
