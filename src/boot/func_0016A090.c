/* func_0016A090 -- 88 bytes.
 *
 * A function of the boot executable at 0x0016A090; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor: sets three floats to 1.0 and the other listed words to 0, and
 * returns the object.
 */

typedef struct Object {
    int unk_00;                /* 0x00 */
    int unk_04;                /* 0x04 */
    int unk_08;                /* 0x08 */
    int unk_0C;                /* 0x0C */
    int unk_10;                /* 0x10 */
    int unk_14;                /* 0x14 */
    int unk_18;                /* 0x18 */
    int unk_1C;                /* 0x1C */
    int unk_20;                /* 0x20 */
    char pad_24[0xC];
    int unk_30;                /* 0x30 */
    float unk_34;              /* 0x34 */
    int unk_38;                /* 0x38 */
    char pad_3C[0xC];
    int unk_48;                /* 0x48 */
    int unk_4C;                /* 0x4C */
    float unk_50;              /* 0x50 */
    char pad_54[0xC];
    float unk_60;              /* 0x60 */
    int unk_64;                /* 0x64 */
    int unk_68;                /* 0x68 */
} Object;

Object *func_0016A090(Object *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->unk_30 = 0;
    self->unk_34 = 1.0f;
    self->unk_38 = 0;
    self->unk_48 = 0;
    self->unk_4C = 0;
    self->unk_50 = 1.0f;
    self->unk_60 = 1.0f;
    self->unk_64 = 0;
    self->unk_68 = 0;
    return self;
}
