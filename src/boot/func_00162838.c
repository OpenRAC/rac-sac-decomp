/* func_00162838 -- 140 bytes.
 *
 * A function of the boot executable at 0x00162838; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls virtual function 16 of each voice of the channel with the
 * argument and returns the last result, or 0 without voices.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)(void *self, float value);          /* 0x04 */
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

int func_00162838(Channel *self, float value)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->vtable[16].func((char *)voice + voice->vtable[16].delta, value);
    }
    return result;
}
