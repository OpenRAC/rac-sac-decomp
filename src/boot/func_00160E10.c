/* func_00160E10 -- 212 bytes.
 *
 * A function of the boot executable at 0x00160E10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a group: calls method 6 of every channel it holds, frees the channel
 * array and then the group itself. Returns 0.
 */

typedef struct Method {
    short offset;    /* 0x00 */
    short index;     /* 0x02 */
    int (*call)();   /* 0x04 */
} Method;

typedef struct Channel {
    char pad_00[0x4C];
    Method *methods;  /* 0x4C */
} Channel;

typedef struct Group {
    int unk_00;
    int count;           /* 0x04 */
    int unk_08;
    int field_0C;        /* 0x0C */
    int field_10;        /* 0x10 */
    Channel **channels;  /* 0x14 */
} Group;

typedef struct Globals {
    int unk_00;
    void *pool;  /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_00201910[];
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);

int func_00160E10(Group *self)
{
    if (self->channels) {
        int i;

        for (i = 0; i < self->count; i++) {
            Channel *channel = self->channels[i];

            if (channel) channel->methods[6].call((char *)channel + channel->methods[6].offset);
        }
        func_00138FD8(D_001B7E50->pool, self->channels, D_00201910, 108, 0);
    }
    func_00138FD8(D_001B7E50->pool, self, D_00201910, 111, 0);
    return 0;
}
