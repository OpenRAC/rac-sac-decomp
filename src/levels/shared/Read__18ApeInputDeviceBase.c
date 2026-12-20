/* Read__18ApeInputDeviceBase -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records playback data, shifts the current button word into the previous
 * word, works out which bits changed and which were released, then hands
 * the device's reader callback the device-relative block to fill.
 */

typedef struct ApeInputSource {
    char pad_00[0x10];
    short block_offset;          /* 0x10 */
    char pad_12[0x2];
    void (*read)(void *block);   /* 0x14 */
} ApeInputSource;

typedef struct ApeInputDeviceBase {
    char pad_00[0xC];
    unsigned int bits_cur;       /* 0x0C */
    unsigned int bits_changed;   /* 0x10 */
    unsigned int bits_released;  /* 0x14 */
    unsigned int bits_prev;      /* 0x18 */
    char pad_1C[0x78];
    ApeInputSource *source;      /* 0x94 */
} ApeInputDeviceBase;

extern void RecordPlaybackData__18ApeInputDeviceBase(ApeInputDeviceBase *self);

void Read__18ApeInputDeviceBase(ApeInputDeviceBase *self)
{
    unsigned int prev;
    unsigned int changed;
    ApeInputSource *source;

    RecordPlaybackData__18ApeInputDeviceBase(self);
    prev = self->bits_prev;
    source = self->source;
    changed = self->bits_cur ^ prev;
    self->bits_prev = self->bits_cur;
    self->bits_changed = changed;
    self->bits_released = prev & changed;
    source->read((char *)self + source->block_offset);
}
