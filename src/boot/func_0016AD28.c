/* func_0016AD28 -- 108 bytes.
 *
 * A function of the boot executable at 0x0016AD28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an output object: its group, its own memory block and then the rest
 * through func_00174CA8, whose result is returned.
 */

typedef struct Globals {
    int unk_00;
    void *pool;             /* 0x04 */
} Globals;

typedef struct Group Group;

typedef struct Output {
    char pad_00[0x28];
    Group *group;           /* 0x28 */
    char pad_2C[0xD0];
    void *channels;         /* 0xFC */
} Output;

extern Globals *D_001B7E50;
extern const char D_00202168[];
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_00160E10(Group *group);
extern int func_00174CA8(Output *self);

int func_0016AD28(Output *self)
{
    if (self->group) {
        func_00160E10(self->group);
        self->group = 0;
    }
    if (self->channels) {
        func_00138FD8(D_001B7E50->pool, self->channels, D_00202168, 126, 0);
        self->channels = 0;
    }
    return func_00174CA8(self);
}
