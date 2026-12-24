/* func_00162B48 -- 172 bytes.
 *
 * A function of the boot executable at 0x00162B48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0xA0 of the method table of every entry of the
 * object's list with the arguments given and returns the result of the
 * last call, or 0 for an empty list.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x0A0 */
    short index;
    int (*call)(void *self, int first, int second, int third);  /* 0x0A4 */
} Method;

typedef struct {
    char pad_000[0xA0];
    Method method;                                              /* 0x0A0 */
} MethodTable;

struct Voice {
    char pad_000[0x4C];
    const MethodTable *methods;                                 /* 0x04C */
};

typedef struct {
    char pad_000[0x84];
    int voiceCount;                                             /* 0x084 */
    Voice *voices[16];                                          /* 0x088 */
} Channel;

int func_00162B48(Channel *self, int first, int second, int third)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->methods->method.call((char *)voice + voice->methods->method.delta, first, second, third);
    }
    return result;
}
