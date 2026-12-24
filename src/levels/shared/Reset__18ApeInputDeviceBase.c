/* Reset__18ApeInputDeviceBase -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the input device's state words and its 0x60-byte block at
 * offset 0x1C, clears two paired words in the 0x80 area, and sets the
 * flag byte at offset 0x90.
 */

typedef struct ApeInputDeviceBase {
    char pad_00[0xC];
    int unk_0C;                         /* 0x0C */
    int unk_10;                         /* 0x10 */
    int unk_14;                         /* 0x14 */
    char pad_18[0x4];
    char block_1C[0x60];                /* 0x1C */
    int unk_7C;                         /* 0x7C */
    int unk_80[2];                      /* 0x80 */
    int unk_88[2];                      /* 0x88 */
    unsigned char flag_90;              /* 0x90 */
} ApeInputDeviceBase;

extern void *memset(void *dst, int c, unsigned int n);

void Reset__18ApeInputDeviceBase(ApeInputDeviceBase *self)
{
    unsigned int i;

    self->unk_0C = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    memset(self->block_1C, 0, sizeof(self->block_1C));
    self->unk_7C = 0;
    for (i = 0; i < 2; i++) {
        self->unk_80[i] = 0;
        self->unk_88[i] = 0;
    }
    self->flag_90 = 1;
}
