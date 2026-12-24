/* func_00162560 -- 172 bytes.
 *
 * A function of the boot executable at 0x00162560; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls virtual function 3 of each voice of the channel with the
 * three arguments and returns the last result, or 0 without voices.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)();          /* 0x04 */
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

int func_00162560(Channel *self, int first, int second, int third)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->vtable[3].func((char *)voice + voice->vtable[3].delta, first, second, third);
    }
    return result;
}
