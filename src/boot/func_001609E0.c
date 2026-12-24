/* func_001609E0 -- 32 bytes.
 *
 * A function of the boot executable at 0x001609E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0015CFD0 with the member at offset 0x0C and 0 and returns the
 * result.
 */

typedef struct Object {
    char pad_00[0xC];
    char field_0C[4];  /* 0x0C */
} Object;

extern int func_0015CFD0(void *thread, int argument_1);

int func_001609E0(Object *self)
{
    return func_0015CFD0(self->field_0C, 0);
}
