/* func_001628C8 -- 252 bytes.
 *
 * A function of the boot executable at 0x001628C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls virtual function 17 of each voice of the channel with the two
 * arguments. With two voices, or with several and field_54 of the sound equal
 * to 0x20000000, the first argument is -1.0 for even voices and 1.0 for odd
 * ones. Returns the last result, or 0 without voices.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)(void *self, float first, float second);          /* 0x04 */
} VirtualEntry;

typedef struct Voice {
    char pad_00[0x4C];
    VirtualEntry *vtable;   /* 0x4C */
} Voice;

typedef struct Sound {
    char pad_00[0x54];
    int field_54;           /* 0x54 */
} Sound;

typedef struct Channel {
    char pad_00[0x14];
    Sound *sound;           /* 0x14 */
    char pad_18[0x6C];
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

int func_001628C8(Channel *self, float first, float second)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        if (self->voiceCount >= 2 &&
            (self->voiceCount == 2 || (self->sound && self->sound->field_54 == 0x20000000))) {
            int even = !(i & 1);

            first = even ? -1.0f : 1.0f;
        }
        result = self->voices[i]->vtable[17].func(
            (char *)self->voices[i] + self->voices[i]->vtable[17].delta, first, second);
    }
    return result;
}
