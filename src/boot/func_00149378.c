/* func_00149378 -- 60 bytes.
 *
 * A function of the boot executable at 0x00149378; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the addresses of two static objects in the first two words of the
 * object and clears eight other words.
 */

typedef struct Global {
    void *unk_00;
    void *unk_04;
    int unk_08;
    int pad_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int pad_28[3];
    int unk_34;
} Global;

extern char D_00289040[], D_00289EB8[];

void func_00149378(Global *self)
{
    self->unk_00 = D_00289040;
    self->unk_04 = D_00289EB8;
    self->unk_14 = 0;
    self->unk_10 = 0;
    self->unk_18 = 0;
    self->unk_08 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->unk_24 = 0;
    self->unk_34 = 0;
}
