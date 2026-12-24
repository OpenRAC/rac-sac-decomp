/* func_0016C858 -- 460 bytes.
 *
 * A function of the boot executable at 0x0016C858; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers a new entry: allocates it, copies the description into it, gives it
 * the next number and puts it into the circular list at 0x1C0, in front of the
 * first link with a higher priority value. The number is also returned through
 * the optional pointer. Returns 0, 37 without a description or 43 when there is
 * no memory.
 * The retail code tests the new entry for null before constructing it and again
 * afterwards, and so does this.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
    struct Link *prev;     /* 0x4 */
    void *data;            /* 0x8 */
    unsigned int priority; /* 0xC */
} Link;

typedef struct {
    int unk_00;            /* 0x00 */
    int unk_04;            /* 0x04 */
    int unk_08;            /* 0x08 */
    int unk_0C;            /* 0x0C */
    int unk_10;            /* 0x10 */
    int unk_14;            /* 0x14 */
    int unk_18;            /* 0x18 */
    int unk_1C;            /* 0x1C */
    int unk_20;            /* 0x20 */
    int unk_24;            /* 0x24 */
    int unk_28;            /* 0x28 */
    int unk_2C;            /* 0x2C */
    Link link;              /* 0x30 */
    int unk_40;            /* 0x40 */
    int unk_44;            /* 0x44 */
    int unk_48;            /* 0x48 */
    int id;                /* 0x4C */
    int unk_50;            /* 0x50 */
    int unk_54;            /* 0x54 */
    int unk_58;            /* 0x58 */
    int unk_5C;            /* 0x5C */
    int unk_60;            /* 0x60 */
    int unk_64;            /* 0x64 */
    int unk_68;            /* 0x68 */
    int unk_6C;            /* 0x6C */
} Entry;

typedef struct {
    char pad_000[0x1C0];
    Link list;             /* 0x1C0 */
    char pad_1D0[0xD8];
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
extern void func_00145588(Link *link);

static __inline__ void ConstructLink(Link *link)
{
    func_0013DA78(link);
    func_00145588(link);
}

static __inline__ Entry *Construct(Entry *entry)
{
    if (entry)
        ConstructLink(&entry->link);
    return entry;
}

static __inline__ void InsertBefore(Link *link, Link *position)
{
    link->prev = position->prev;
    link->next = position;
    position->prev = link;
    link->prev->next = link;
}

static __inline__ void InsertSorted(Link *link, Link *list,
                                    unsigned int priority)
{
    Link *position = list->next;

    do {
        if (priority < position->priority) {
            link->priority = priority;
            InsertBefore(link, position);
            return;
        }
        position = position->next;
    } while (position->prev != list);
}

int func_0016C858(Owner *self, const Entry *description, int *id,
                  unsigned int priority)
{
    Entry *entry;

    if (!description)
        return 37;
    entry = (Entry *)func_00139130(D_001B7E50->pool, sizeof(Entry), D_00202428,
                                   652, 0);
    entry = Construct(entry);
    if (!entry)
        return 43;

    entry->unk_00 = description->unk_00;
    entry->unk_04 = description->unk_04;
    entry->unk_0C = description->unk_0C;
    entry->unk_08 = description->unk_08;
    entry->unk_10 = description->unk_10;
    entry->unk_14 = description->unk_14;
    entry->unk_18 = description->unk_18;
    entry->unk_1C = description->unk_1C;
    entry->unk_20 = description->unk_20;
    entry->unk_24 = description->unk_24;
    entry->unk_28 = description->unk_28;
    entry->unk_2C = description->unk_2C;
    entry->unk_40 = description->unk_40;
    entry->unk_44 = description->unk_44;
    entry->unk_48 = description->unk_48;
    entry->unk_50 = description->unk_50;
    entry->unk_54 = description->unk_54;
    entry->unk_58 = description->unk_58;
    entry->unk_5C = description->unk_5C;
    entry->unk_60 = description->unk_60;
    entry->unk_64 = description->unk_64;
    entry->unk_68 = description->unk_68;
    entry->unk_6C = description->unk_6C;
    entry->id = self->nextId++;
    InsertSorted(&entry->link, &self->list, priority);

    if (id)
        *id = entry->id;
    return 0;
}
