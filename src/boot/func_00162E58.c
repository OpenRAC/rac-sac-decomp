/* func_00162E58 -- 156 bytes.
 *
 * A function of the boot executable at 0x00162E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0xE8 of the method table of every entry of the
 * object's list with the arguments given and returns the result of the
 * last call, or 0 for an empty list.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x0E8 */
    short index;
    int (*call)(void *self, float first, float second);         /* 0x0EC */
} Method;

typedef struct {
    char pad_000[0xE8];
    Method method;                                              /* 0x0E8 */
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

int func_00162E58(Channel *self, float first, float second)
{
    int result = 0;
    int i;

    for (i = 0; i < self->voiceCount; i++) {
        Voice *voice = self->voices[i];

        result = voice->methods->method.call((char *)voice + voice->methods->method.delta, first, second);
    }
    return result;
}
