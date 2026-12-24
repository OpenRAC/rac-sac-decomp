/* func_00145220 -- 160 bytes.
 *
 * A function of the boot executable at 0x00145220; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Obtains an object from method 36 of the first voice of a channel, passes
 * it with the two arguments and 0 to func_00148A08 and then sets bit 0x20 of the
 * channel flags. Returns 37 when the first argument is null, 36 when the
 * channel has no voice, the result of a call that fails, otherwise 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Real {
    char pad_00[0x4C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x4];
    unsigned int flags;
} Channel;

extern int func_00148A08(void *head, void *unit, int a, void *result);

static __inline__ int GetHead(Channel *self, void **head)
{
    Real *real;
    if (!head) return 37;
    real = self->reals[0];
    if (!real) return 36;
    return real->methods[36].call((char *)real + real->methods[36].delta, head);
}

int func_00145220(Channel *self, void *unit, void *result)
{
    void *head;
    int r;
    if (!unit) return 37;
    r = GetHead(self, &head);
    if (r) return r;
    r = func_00148A08(head, unit, 0, result);
    if (r) return r;
    self->flags |= 0x20;
    return 0;
}
