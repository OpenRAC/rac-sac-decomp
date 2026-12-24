/* func_001728A8 -- 268 bytes.
 *
 * A function of the boot executable at 0x001728A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies count levels, each limited to 0..1, into one row of the level
 * table of the attached channel, then passes the channel's value at +0xCC
 * to the method at +0xA8. The table is created first if it is missing; the
 * function returns 43 if that fails, and 0 when no channel is attached.
 */

struct BufferPool {
    int unk_00;
    void *buffers;              /* 0x04 */
    struct System *system;      /* 0x08 */
};

struct System {
    char pad_000[0x504];
    int blockLength;            /* 0x504 */
    char pad_508[0x464];
    struct BufferPool pool;     /* 0x96C */
};

struct Channel {
    char pad_000[0xCC];
    float field_CC;
    char pad_0D0[0x68];
    float *levels;              /* 0x138 */
};

struct Methods {
    char pad_00[0xA8];
    short delta_A8;             /* 0xA8 */
    short index_AA;
    int (*method_AC)(void *self, float value);
};

struct Object {
    struct System *system;      /* 0x00 */
    char pad_04[8];
    struct Channel *channel;    /* 0x0C */
    char pad_10[0x3C];
    struct Methods *methods;    /* 0x4C */
};

extern int func_0015D2D8(struct BufferPool *pool, float **data);

int func_001728A8(struct Object *self, int row, float *levels, int count)
{
    int i;

    if (self->channel == 0)
        return 0;
    if (self->channel->levels == 0) {
        func_0015D2D8(&self->system->pool, &self->channel->levels);
        if (self->channel->levels == 0)
            return 43;
    }
    for (i = 0; i < count; i++) {
        float level = levels[i];

        if (level < 0.0f)
            level = 0.0f;
        if (level > 1.0f)
            level = 1.0f;
        self->channel->levels[row * self->system->blockLength + i] = level;
    }
    return self->methods->method_AC((char *)self + self->methods->delta_A8,
                                    self->channel->field_CC);
}
