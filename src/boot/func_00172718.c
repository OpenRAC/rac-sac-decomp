/* func_00172718 -- 48 bytes.
 *
 * A function of the boot executable at 0x00172718; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the three parameters in fields +0x24, +0x00 and +0x10, sets field
 * +0x30 to -1 and clears the sound pointer, the flags, the mode and two
 * more fields. Returns 0.
 */

struct Object {
    void *system;       /* 0x00 */
    char pad_04[0xC];
    void *field_10;     /* 0x10 */
    void *sound;        /* 0x14 */
    char pad_18[4];
    unsigned int mode;  /* 0x1C */
    unsigned int flags; /* 0x20 */
    int index;          /* 0x24 */
    int field_28;       /* 0x28 */
    int field_2C;       /* 0x2C */
    int field_30;       /* 0x30 */
};

int func_00172718(struct Object *self, int index, void *system, void *field_10)
{
    self->index = index;
    self->field_30 = -1;
    self->field_10 = field_10;
    self->system = system;
    self->flags = 0;
    self->mode = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->sound = 0;
    return 0;
}
