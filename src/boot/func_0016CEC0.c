/* func_0016CEC0 -- 516 bytes.
 *
 * A function of the boot executable at 0x0016CEC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers a new entry: allocates it, copies the fields of the description
 * into it, gives it the next number and puts it at the end of the circular
 * list at 0x234. The number is also returned through the optional pointer.
 * Returns 0, 37 without a description or 43 when there is no memory. The
 * retail code copies the fields 0x64 and 0x68 twice and tests the new entry
 * for null before constructing it and again afterwards, and so does this.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
    struct Link *prev;     /* 0x4 */
    void *data;            /* 0x8 */
} Link;

typedef struct {
    int unk_00;             /* 0x00 */
    int unk_04;             /* 0x04 */
    int unk_08;             /* 0x08 */
    int unk_0C;             /* 0x0C */
    int unk_10;             /* 0x10 */
    int unk_14;             /* 0x14 */
    int unk_18;             /* 0x18 */
    int unk_1C;             /* 0x1C */
    int unk_20;             /* 0x20 */
    int unk_24;             /* 0x24 */
    int unk_28;             /* 0x28 */
    int unk_2C;             /* 0x2C */
    int unk_30;             /* 0x30 */
    Link link;              /* 0x34 */
    int unk_40;             /* 0x40 */
    int unk_44;             /* 0x44 */
    int unk_48;             /* 0x48 */
    int id;                 /* 0x4C */
    int unk_50;             /* 0x50 */
    int unk_54;             /* 0x54 */
    int unk_58;             /* 0x58 */
    int unk_5C;             /* 0x5C */
    int unk_60;             /* 0x60 */
    int unk_64;             /* 0x64 */
    int unk_68;             /* 0x68 */
    int unk_6C;             /* 0x6C */
    int unk_70;             /* 0x70 */
    int unk_74;             /* 0x74 */
    int unk_78;             /* 0x78 */
    int unk_7C;             /* 0x7C */
    int unk_80;             /* 0x80 */
    int unk_84;             /* 0x84 */
    int unk_88;             /* 0x88 */
    int unk_8C;             /* 0x8C */
    int unk_90;             /* 0x90 */
    int unk_94;             /* 0x94 */
    int unk_98;             /* 0x98 */
    int unk_9C;             /* 0x9C */
    int unk_A0;             /* 0xA0 */
} Entry;

typedef struct {
    char pad_000[0x234];
    Link list;             /* 0x234 */
    char pad_240[0x68];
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

int func_0016CEC0(Owner *self, const Entry *description, int *id)
{
    Entry *entry;

    if (!description)
        return 37;
    entry = (Entry *)func_00139130(D_001B7E50->pool, sizeof(Entry), D_00202428,
                                   924, 0);
    entry = Construct(entry);
    if (!entry)
        return 43;

    entry->unk_00 = description->unk_00;
    entry->unk_04 = description->unk_04;
    entry->unk_08 = description->unk_08;
    entry->unk_0C = description->unk_0C;
    entry->unk_10 = description->unk_10;
    entry->unk_14 = description->unk_14;
    entry->unk_18 = description->unk_18;
    entry->unk_1C = description->unk_1C;
    entry->unk_64 = description->unk_64;
    entry->unk_68 = description->unk_68;
    entry->unk_20 = description->unk_20;
    entry->unk_24 = description->unk_24;
    entry->unk_28 = description->unk_28;
    entry->unk_2C = description->unk_2C;
    entry->unk_30 = description->unk_30;
    entry->unk_50 = description->unk_50;
    entry->unk_54 = description->unk_54;
    entry->unk_58 = description->unk_58;
    entry->unk_5C = description->unk_5C;
    entry->unk_60 = description->unk_60;
    entry->unk_64 = description->unk_64;
    entry->unk_68 = description->unk_68;
    entry->unk_6C = description->unk_6C;
    entry->unk_70 = description->unk_70;
    entry->unk_74 = description->unk_74;
    entry->unk_7C = description->unk_7C;
    entry->unk_80 = description->unk_80;
    entry->unk_84 = description->unk_84;
    entry->unk_88 = description->unk_88;
    entry->unk_8C = description->unk_8C;
    entry->unk_90 = description->unk_90;
    entry->unk_94 = description->unk_94;
    entry->unk_98 = description->unk_98;
    entry->unk_9C = description->unk_9C;
    entry->unk_78 = description->unk_78;
    entry->unk_40 = description->unk_40;
    entry->unk_44 = description->unk_44;
    entry->unk_48 = description->unk_48;
    entry->unk_A0 = description->unk_A0;
    entry->id = self->nextId++;
    InsertBefore(&entry->link, &self->list);

    if (id)
        *id = entry->id;
    return 0;
}
