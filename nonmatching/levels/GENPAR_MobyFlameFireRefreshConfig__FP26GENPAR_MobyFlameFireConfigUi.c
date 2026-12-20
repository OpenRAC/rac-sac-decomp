/* GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi -- 432 bytes. LEVEL1.REL 0x14B2C8 (19 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x78; 17 of 108 words differ.
 * The attempt loads the packed colour word once into a register and reuses
 * it for the channels, while retail reloads the word from the config before
 * each channel is extracted, so the register usage and the
 * unsigned-to-float conversion sequences are arranged differently from the
 * first channel onward. Mismatch class: redundant-load elimination (CSE)
 * versus reload.
 *
 * Refreshes derived values of a flame effect configuration: scaled
 * random-range deltas, a clamped reciprocal of one parameter, and the four
 * colour channels of a packed colour word converted to floats.
 *
 * Reopen with each channel read through its own differently typed access to
 * the word (for example separate byte-wise reads written between the float
 * stores), so the compiler cannot treat the loads as the same value and
 * must reload.
 */
typedef struct GENPAR_MobyFlameFireConfig {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    union {
        unsigned int word;
        struct {
            unsigned short lo;
            unsigned short hi;
        } half;
        unsigned char byte[4];
    } color_1C;
    char pad_20[4];
    float f_24;
    float f_28;
    float f_2C;
    float f_30;
    float f_34;
    float f_38;
    float f_3C;
    float f_40;
    float f_44;
    float f_48;
    float f_4C;
    float f_50;
    float f_54;
    float f_58;
} GENPAR_MobyFlameFireConfig;

static __inline__ float Channel(unsigned int v)
{
    return (float)(v & 0xFF);
}

void GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(GENPAR_MobyFlameFireConfig *self, unsigned int flags)
{
    self->f_34 = (self->f_04 - self->f_00) * 4.656612873077393e-10f;
    self->f_38 = (self->f_0C - self->f_08) * 4.656612873077393e-10f;
    self->f_3C = self->f_14 - self->f_18;
    self->f_40 = (self->f_10 > 0.9900000095367432f) ? 100.0f : 1.0f / (1.0f - self->f_10);
    self->f_44 = Channel(self->color_1C.word);
    self->f_48 = Channel(self->color_1C.word >> 8);
    self->f_4C = Channel(self->color_1C.half.hi);
    self->f_50 = Channel(self->color_1C.byte[3]);
    self->f_54 = (self->f_28 - self->f_24) * 4.656612873077393e-10f;
    self->f_58 = (self->f_30 - self->f_2C) * 4.656612873077393e-10f;
}
