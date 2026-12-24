/* func_00162EF8 -- 140 bytes.
 *
 * A function of the boot executable at 0x00162EF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0xF0 of the method table of every entry of the
 * object's list with the arguments given and returns the result of the
 * last call, or 0 for an empty list.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x0F0 */
    short index;
    int (*call)(void *self, int value);                         /* 0x0F4 */
} Method;

typedef struct {
    char pad_000[0xF0];
    Method method;                                              /* 0x0F0 */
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

int func_00162EF8(Channel *self, int value)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->methods->method.call((char *)voice + voice->methods->method.delta, value);
    }
    return result;
}
