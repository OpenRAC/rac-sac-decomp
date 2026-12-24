/* func_0016AB40 -- 312 bytes.
 *
 * A function of the boot executable at 0x0016AB40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the group of an object and its array of entries of 80 bytes,
 * constructs every entry and puts it into the group. Does nothing for a count
 * of 0. Returns 0, 78 when the word at 0x34 is not set, 43 when there is no
 * memory, or the error of func_00160D80.
 * The retail code tests the address of each entry for null before constructing
 * it, and so does this.
 */

typedef struct Group {
    char pad_00[0x18];
} Group;

typedef struct Entry {
    char pad_00[0x50];
} Entry;

typedef struct Object {
    char pad_000[0x28];
    Group *group;               /* 0x028 */
    char pad_02C[0x8];
    void *unk_34;               /* 0x034 */
    Group *ownGroup;            /* 0x038 */
    char pad_03C[0xC0];
    Entry *entries;             /* 0x0FC */
} Object;

typedef struct Globals {
    int unk_00;
    void *pool;                 /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_00202168[];

extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern Group *func_00160D60(Group *group);
extern int func_00160D80(Group *group, void *first, Object *second, int count);
extern int func_00160F28(Group *group, int index, Entry *entry, int value);
extern Entry *func_00170CF0(Entry *entry);

static __inline__ Group *CreateGroup(Group *group)
{
    if (group) group = func_00160D60(group);
    return group;
}

static __inline__ Entry *CreateEntry(Entry *entry)
{
    if (entry) entry = func_00170CF0(entry);
    return entry;
}

int func_0016AB40(Object *self, int count)
{
    int result;
    int i;

    if (!self->unk_34) return 78;
    if (count) {
        self->ownGroup = CreateGroup(func_00138058(D_001B7E50->pool, sizeof(Group), D_00202168, 71, 0, 0));
        self->group = self->ownGroup;
        if (!self->group) return 43;
        result = func_00160D80(self->group, self->unk_34, self, count);
        if (result) return result;
        self->entries = func_00139130(D_001B7E50->pool, count * sizeof(Entry), D_00202168, 83, 0);
        if (!self->entries) return 43;
        for (i = 0; i < count; i++) {
            CreateEntry(&self->entries[i]);
            func_00160F28(self->group, i, &self->entries[i], 0);
        }
    }
    return 0;
}
