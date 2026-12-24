/* func_00162A48 -- 252 bytes.
 *
 * A function of the boot executable at 0x00162A48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls virtual function 19 of each voice of the channel with the
 * eight arguments and returns the last result, or 0 without voices.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)(void *self, float first, float second, float third, float fourth,
        float fifth, float sixth, float seventh, float eighth);          /* 0x04 */
} VirtualEntry;

typedef struct Voice {
    char pad_00[0x4C];
    VirtualEntry *vtable;   /* 0x4C */
} Voice;

typedef struct Channel {
    char pad_00[0x84];
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

int func_00162A48(Channel *self, float first, float second, float third, float fourth,
    float fifth, float sixth, float seventh, float eighth)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->vtable[19].func((char *)voice + voice->vtable[19].delta,
            first, second, third, fourth, fifth, sixth, seventh, eighth);
    }
    return result;
}
