/* func_001626A0 -- 208 bytes.
 *
 * A function of the boot executable at 0x001626A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a mode on: calls func_00172418, then virtual function 39 of the sound,
 * then virtual function 37 of each voice with the low three bits of the mode
 * cleared. The first two stop the function when they return an error.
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

typedef struct Sound {
    char pad_000[0x130];
    VirtualEntry *vtable;   /* 0x130 */
} Sound;

typedef struct Channel {
    char pad_00[0x14];
    Sound *sound;           /* 0x14 */
    char pad_18[0x6C];
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

extern int func_00172418(Channel *self, unsigned int mode);

int func_001626A0(Channel *self, unsigned int mode)
{
    int result;
    int i;

    result = func_00172418(self, mode);
    if (result) return result;
    result = self->sound->vtable[39].func((char *)self->sound + self->sound->vtable[39].delta, mode);
    if (result) return result;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->vtable[37].func((char *)voice + voice->vtable[37].delta, mode & ~7);
    }
    return result;
}
