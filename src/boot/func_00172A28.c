/* func_00172A28 -- 68 bytes.
 *
 * A function of the boot executable at 0x00172A28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the value at +0xCC of the attached channel to the method at +0x78
 * of the object and returns its result; returns 0 without a channel.
 */

struct Channel {
    char pad_00[0xCC];
    float field_CC;
};

struct Methods {
    char pad_00[0x78];
    short delta_78;             /* 0x78 */
    short index_7A;
    int (*method_7C)(void *self, float value);
};

struct Object {
    char pad_00[0xC];
    struct Channel *channel;    /* 0x0C */
    char pad_10[0x3C];
    struct Methods *methods;    /* 0x4C */
};

int func_00172A28(struct Object *self)
{
    if (self->channel == 0)
        return 0;
    return self->methods->method_7C((char *)self + self->methods->delta_78,
                                    self->channel->field_CC);
}
