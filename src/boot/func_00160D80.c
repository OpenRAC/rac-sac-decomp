/* func_00160D80 -- 144 bytes.
 *
 * A function of the boot executable at 0x00160D80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initializes a group: allocates the array for count channel pointers and
 * stores the count and two more values. Returns 0, or 37 for a negative count or
 * a failed allocation.
 */

typedef struct Channel Channel;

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
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);

int func_00160D80(Group *self, int first, int second, int count)
{
    if (count < 0) return 37;
    if (count) {
        self->channels = func_00139130(D_001B7E50->pool, count * sizeof(Channel *), D_00201910, 64, 0);
        if (!self->channels) return 37;
    }
    self->count = count;
    self->field_0C = first;
    self->field_10 = second;
    return 0;
}
