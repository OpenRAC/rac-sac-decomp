/* func_00163060 -- 44 bytes.
 *
 * A function of the boot executable at 0x00163060; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at offset 0x118 of the method table of the first entry of the
 * object's list with the arguments given and returns its result.
 */

typedef struct Voice Voice;

typedef struct {
    short delta;                                                /* 0x118 */
    short index;
    int (*call)(void *self, int first, int second, int third);  /* 0x11C */
} Method;

typedef struct {
    char pad_000[0x118];
    Method method;                                              /* 0x118 */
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

int func_00163060(Channel *self, int first, int second, int third)
{
    Voice *voice = self->voices[0];

    return voice->methods->method.call((char *)voice + voice->methods->method.delta, first, second, third);
}
