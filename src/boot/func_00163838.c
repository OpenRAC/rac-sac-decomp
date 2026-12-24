/* func_00163838 -- 104 bytes.
 *
 * A function of the boot executable at 0x00163838; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * With a second argument, returns 0 at once if field 0x3C is set; otherwise
 * passes the argument to func_00163F70 and sets the field. Without one, calls
 * func_00163F70 with 0 and clears the field. A nonzero result of the call is
 * returned and leaves the field as it was.
 */

typedef struct Stream {
    char pad_00[0x3C];
    int field_3C;                            /* 0x3C */
} Stream;

extern int func_00163F70(Stream *self, void *argument);

int func_00163838(Stream *self, void *argument)
{
    int result;

    if (argument != 0) {
        if (self->field_3C == 0) {
            result = func_00163F70(self, argument);
            if (result != 0) {
                return result;
            }
            self->field_3C = 1;
        }
    } else {
        result = func_00163F70(self, 0);
        if (result != 0) {
            return result;
        }
        self->field_3C = 0;
    }
    return 0;
}
