/* func_FE_041DF0 -- 1336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the value lines of one configuration entry: a line that ends in a
 * colon opens a nested block for the child entries, the lines before it are
 * read as one value, a four-part vector or a new array. The retail code
 * tests for surplus lines on a type other than 6 and 7 before it marks the
 * entry as found, although both branches do the same. It also
 * clears the result again for an unknown type, and looks for the colon again
 * in the array loops, which already end before that line.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/SHARED/Config/config/LEVEL_01_1193E8.c.
 */

typedef struct Entry {
    char *name;             /* 0x00 */
    void *target;           /* 0x04 */
    int count;              /* 0x08 */
    int type;               /* 0x0C */
    unsigned char found;    /* 0x10 */
    struct Entry *children; /* 0x14 */
    int childCount;         /* 0x18 */
    float minimum;          /* 0x1C */
    float maximum;          /* 0x20 */
} Entry;

extern char D_FE_001C1488[][512];

extern unsigned int strlen(const char *s);
extern unsigned int fptoui(float x);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void func_FE_0417E8(Entry *entries, int count, int first, int last, int context);
extern int func_FE_041338(const char *text, int *value, int minimum, int maximum, int context);
extern int func_FE_0413B0(const char *text, unsigned int *value, unsigned int minimum, unsigned int maximum, int context);
extern int func_FE_041430(const char *text, float *value, int context, float minimum, float maximum);
extern int func_FE_0414B0(const char *text, unsigned char *value, int context);
extern int func_FE_0415B8(const char *text, char **value, int context);
extern int func_FE_041640(const char *x, const char *y, const char *z, const char *w, void *value, int context, float minimum, float maximum);

static __inline__ void *AllocValues(unsigned int size)
{
    return size ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ int IsType(const Entry *entry, int type)
{
    return entry->type == type;
}

void func_FE_041DF0(Entry *entries, int index, int lineCount, int context)
{
    Entry *entry = &entries[index];
    int result = 0;
    int available = lineCount;
    int block = -1;
    int needed;
    int i;

    entry->count = 0;
    for (i = 0; i < lineCount; i++) {
        if (D_FE_001C1488[i][strlen(D_FE_001C1488[i]) - 1] == ':') {
            available = i;
            block = available;
            break;
        }
    }
    if (entry->found)
        return;
    if (block != -1)
        func_FE_0417E8(entry->children, entry->childCount, block, lineCount, context);
    needed = entry->type == 5 ? 4 : 1;
    if (available < needed)
        return;
    entry->count = needed;
    switch (entry->type) {
    case 0:
        result = func_FE_041338(D_FE_001C1488[0], entry->target, entry->minimum, entry->maximum, context);
        break;
    case 1: {
        unsigned int *target = entry->target;

        result = func_FE_0413B0(D_FE_001C1488[0], target, fptoui(entry->minimum), fptoui(entry->maximum), context);
        break;
    }
    case 2:
        result = func_FE_041430(D_FE_001C1488[0], entry->target, context, entry->minimum, entry->maximum);
        break;
    case 3:
        result = func_FE_0414B0(D_FE_001C1488[0], entry->target, context);
        break;
    case 4:
        result = func_FE_0415B8(D_FE_001C1488[0], entry->target, context);
        break;
    case 5:
        result = func_FE_041640(D_FE_001C1488[0], D_FE_001C1488[1], D_FE_001C1488[2], D_FE_001C1488[3], entry->target, context, entry->minimum, entry->maximum);
        break;
    case 6: {
        int *values = AllocValues(available * 4);
        int j;

        *(int **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_FE_001C1488[j][strlen(D_FE_001C1488[j]) - 1] != ':'; j++)
            result = func_FE_041338(D_FE_001C1488[j], &values[j], entry->minimum, entry->maximum, context);
        break;
    }
    case 7: {
        unsigned int *values = AllocValues(available * 4);
        int j;

        *(unsigned int **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_FE_001C1488[j][strlen(D_FE_001C1488[j]) - 1] != ':'; j++)
            result = func_FE_0413B0(D_FE_001C1488[j], &values[j], fptoui(entry->minimum), fptoui(entry->maximum), context);
        break;
    }
    case 8: {
        float *values = AllocValues(available * 4);
        int j;

        *(float **)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_FE_001C1488[j][strlen(D_FE_001C1488[j]) - 1] != ':'; j++)
            result = func_FE_041430(D_FE_001C1488[j], &values[j], context, entry->minimum, entry->maximum);
        break;
    }
    case 9: {
        char **values = AllocValues(available * 4);
        int j;

        if (values == 0)
            return;
        *(char ***)entry->target = values;
        entry->count = available;
        for (j = 0; j < available && D_FE_001C1488[j][strlen(D_FE_001C1488[j]) - 1] != ':'; j++)
            result = func_FE_0415B8(D_FE_001C1488[j], &values[j], context);
        break;
    }
    default:
        result = 0;
        break;
    }
    if (result) {
        if (needed < available && !IsType(entry, 6) && !IsType(entry, 7)) {
            entry->found = 1;
        } else {
            entry->found = 1;
        }
    }
}
