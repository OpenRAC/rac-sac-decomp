/* func_00163030 -- 44 bytes.
 *
 * A function of the boot executable at 0x00163030; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0x110 of the method table of the first entry of the
 * object's list with the arguments given and returns its result.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x110 */
    short index;
    int (*call)(void *self, int first, int second, int third, int fourth); /* 0x114 */
} Method;

typedef struct {
    char pad_000[0x110];
    Method method;                                              /* 0x110 */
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

int func_00163030(Channel *self, int first, int second, int third, int fourth)
{
    Voice *voice = self->voices[0];

    return voice->methods->method.call((char *)voice + voice->methods->method.delta, first, second, third, fourth);
}
