/* func_0016CBD0 -- 392 bytes.
 *
 * A function of the boot executable at 0x0016CBD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers a new entry: allocates it, copies the description with its name
 * into it, gives it the next number and puts it at the end of the circular list
 * at 0x160. The number is also returned through the optional pointer. Returns
 * 0, 37 without a description or 43 when there is no memory.
 * The retail code tests the new entry for null before constructing it and again
 * afterwards, and so does this.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
    struct Link *prev;     /* 0x4 */
    void *data;            /* 0x8 */
} Link;

typedef struct {
    char name[0x20];       /* 0x00 */
    int unk_20;            /* 0x20 */
    int unk_24;            /* 0x24 */
    int unk_28;            /* 0x28 */
    int unk_2C;            /* 0x2C */
    int unk_30;            /* 0x30 */
    int unk_34;            /* 0x34 */
    int unk_38;            /* 0x38 */
    int unk_3C;            /* 0x3C */
    int unk_40;            /* 0x40 */
    int unk_44;            /* 0x44 */
    int unk_48;            /* 0x48 */
    int unk_4C;            /* 0x4C */
    int unk_50;            /* 0x50 */
    int unk_54;            /* 0x54 */
    int unk_58;            /* 0x58 */
    Link link;              /* 0x5C */
    int unk_68;            /* 0x68 */
    int unk_6C;            /* 0x6C */
    int unk_70;            /* 0x70 */
    int unk_74;            /* 0x74 */
    int unk_78;            /* 0x78 */
    int id;                /* 0x7C */
    int unk_80;            /* 0x80 */
    int unk_84;            /* 0x84 */
    int unk_88;            /* 0x88 */
} Entry;

typedef struct {
    char pad_000[0x160];
    Link list;             /* 0x160 */
    char pad_16C[0x13C];
    int nextId;            /* 0x2A8 */
} Owner;

typedef struct {
    int unk_00;            /* 0x0 */
    void *pool;            /* 0x4 */
} GlobalState;

extern GlobalState *D_001B7E50;
extern const char D_00202428[];

extern void *func_00139130(void *pool, int size, const char *file, int line,
                           unsigned int type);
extern void func_0013DA78(void *link);
extern char *func_001532E8(char *to, const char *from);

static __inline__ Entry *Construct(Entry *entry)
{
    if (entry)
        func_0013DA78(&entry->link);
    return entry;
}

static __inline__ void InsertBefore(Link *link, Link *position)
{
    link->prev = position->prev;
    link->next = position;
    position->prev = link;
    link->prev->next = link;
}

int func_0016CBD0(Owner *self, const Entry *description, int *id)
{
    Entry *entry;

    if (!description)
        return 37;
    entry = (Entry *)func_00139130(D_001B7E50->pool, sizeof(Entry), D_00202428,
                                   784, 0);
    entry = Construct(entry);
    if (!entry)
        return 43;

    func_001532E8(entry->name, description->name);
    entry->unk_20 = description->unk_20;
    entry->unk_24 = description->unk_24;
    entry->unk_28 = description->unk_28;
    entry->unk_2C = description->unk_2C;
    entry->unk_30 = description->unk_30;
    entry->unk_34 = description->unk_34;
    entry->unk_38 = description->unk_38;
    entry->unk_3C = description->unk_3C;
    entry->unk_40 = description->unk_40;
    entry->unk_44 = description->unk_44;
    entry->unk_48 = description->unk_48;
    entry->unk_4C = description->unk_4C;
    entry->unk_50 = description->unk_50;
    entry->unk_54 = description->unk_54;
    entry->unk_58 = description->unk_58;
    entry->unk_6C = description->unk_6C;
    entry->unk_74 = description->unk_74;
    entry->unk_70 = description->unk_70;
    entry->unk_68 = description->unk_68;
    entry->unk_78 = description->unk_78;
    entry->unk_84 = description->unk_84;
    entry->unk_88 = description->unk_88;
    entry->id = self->nextId++;
    InsertBefore(&entry->link, &self->list);

    if (id)
        *id = entry->id;
    return 0;
}
