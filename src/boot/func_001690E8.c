/* func_001690E8 -- 148 bytes.
 *
 * A function of the boot executable at 0x001690E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initializes the fields of an object from two values, clears its name and
 * the remaining fields. Returns 0.
 */

typedef struct Object {
    char pad_00[0x10];
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    char name[256];             /* 0x028 */
    char pad_128[0x20];
    int unk_148;
    int unk_14C;
    int unk_150;
    int unk_154;
    int unk_158;
    int blockSize;              /* 0x15C */
    int unk_160;
    int unk_164;
    int unk_168;
    int unk_16C;
    int unk_170;
    int unk_174;
    int unk_178;
    int unk_17C;
    int unk_180;
    int unk_184;
    int unk_188;
    int unk_18C;
    int unk_190;
} Object;

extern void *func_001848AC(void *memory, int value, unsigned int size);

int func_001690E8(Object *self, int value, int blockSize)
{
    self->blockSize = blockSize;
    self->unk_184 = 3;
    self->unk_17C = 0;
    self->unk_20 = 0;
    self->unk_1C = 0;
    self->unk_188 = 0;
    self->unk_170 = 0;
    self->unk_18C = 0;
    self->unk_190 = 0;
    self->unk_154 = 0;
    self->unk_164 = 0;
    self->unk_168 = 0;
    self->unk_16C = 0;
    self->unk_160 = 0;
    self->unk_150 = 0;
    self->unk_158 = 0;
    self->unk_178 = 0;
    self->unk_148 = 0;
    self->unk_14C = 0;
    self->unk_180 = 0;
    self->unk_174 = 0;
    self->unk_18 = self->unk_10 = self->unk_14 = value;
    func_001848AC(self->name, 0, sizeof(self->name));
    return 0;
}
