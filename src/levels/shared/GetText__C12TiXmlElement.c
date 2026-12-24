/* GetText__C12TiXmlElement -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the value string of the element's indexed child text entry, or
 * null when the element's flag bit is clear.
 */

typedef struct TiXmlElement TiXmlElement;

typedef struct TiXmlTextEntry {
    char pad_00[4];             /* 0x00 */
    const char *value;          /* 0x04 */
} TiXmlTextEntry;

typedef struct TiXmlEntryList {
    char pad_00[0x10];          /* 0x00 */
    TiXmlTextEntry **entries;   /* 0x10 */
} TiXmlEntryList;

typedef struct TiXmlEntryArr {
    char pad_00[0x14];          /* 0x00 */
    TiXmlTextEntry *entries[1]; /* 0x14 */
} TiXmlEntryArr;

typedef struct TiXmlEntryOwner {
    char pad_00[0x30];          /* 0x00 */
    TiXmlEntryArr *arr;         /* 0x30 */
} TiXmlEntryOwner;

struct TiXmlElement {
    char pad_00[0x14];          /* 0x00 */
    void *first;                /* 0x14 */

    char pad_18[0x4];           /* 0x18 */
    union {
        unsigned int flags;     /* 0x1C */
        struct {
            unsigned short hi;  /* 0x1C */
            unsigned short index;   /* 0x1E */
        } s;
    } w1c;
    TiXmlEntryList *list;       /* 0x20 */
};

const char *GetText__C12TiXmlElement(const TiXmlElement *self)
{
    TiXmlTextEntry *entry;

    if (self->w1c.flags & 1) {
        if (self->list != 0) {
            entry = self->list->entries[self->w1c.s.index];
        } else {
            TiXmlEntryOwner *owner = (self->first != 0) ? (TiXmlEntryOwner *)((char *)self->first - 4) : 0;
            entry = owner->arr->entries[self->w1c.s.index];
        }
        return entry->value;
    }
    return 0;
}
