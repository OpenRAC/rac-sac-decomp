/* func_FE_042490 -- 2140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Parses one line of a sectioned config file. A leading [section] tag selects
 * the current section; the rest of the line names an entry of that section.
 * The section's entry table is created with default values on first use, then
 * the entry takes the next free slot and its value words are handed on.
 *
 * The retail code itself copies the minimum and maximum of each member twice, and tests
 * the string and list types one by one although their branches do the same thing.
 */

typedef unsigned int u32;

enum CfgType {
    CFG_FIELDS = -1,
    CFG_INT = 0,
    CFG_UINT = 1,
    CFG_FLOAT = 2,
    CFG_BOOL = 3,
    CFG_STRING = 4,
    CFG_VECTOR = 5,
    CFG_INT_LIST = 6,
    CFG_UINT_LIST = 7,
    CFG_FLOAT_LIST = 8,
    CFG_STRING_LIST = 9
};

#define MAX_ENTRIES 0x400
#define MAX_WORDS   0x100
#define WORD_SIZE   0x200

/* Description of one member of a structured entry. */
typedef struct CfgMemberDesc {
    const char *name;           /* 0x00 */
    int type;                   /* 0x04 */
    float minimum;               /* 0x08 */
    float maximum;               /* 0x0C */
} CfgMemberDesc;

typedef struct CfgMember {
    const char *name;           /* 0x00 */
    void *value;                /* 0x04 */
    char pad_08[4];             /* 0x08 */
    int type;                   /* 0x0C */
    unsigned char isSet;       /* 0x10 */
    char pad_11[3];             /* 0x11 */
    float minimum;               /* 0x14 */
    float maximum;               /* 0x18 */
} CfgMember;

typedef struct CfgEntry {
    char *name;                 /* 0x00 */
    void *value;                /* 0x04 */
    char pad_08[4];             /* 0x08 */
    int type;                   /* 0x0C */
    unsigned char isSet;       /* 0x10 */
    char pad_11[3];             /* 0x11 */
    CfgMember *members;         /* 0x14 */
    int memberCount;            /* 0x18 */
    float minimum;              /* 0x1C */
    float maximum;              /* 0x20 */
} CfgEntry;

typedef struct CfgSection {
    const char *name;           /* 0x00 */
    CfgEntry *entries;          /* 0x04 */
    int entryCount;             /* 0x08 */
    int type;                   /* 0x0C */
    const CfgMemberDesc *members; /* 0x10 */
    int memberCount;            /* 0x14 */
    unsigned char found;        /* 0x18 */
    char pad_19[3];             /* 0x19 */
    float minimum;              /* 0x1C */
    float maximum;              /* 0x20 */
} CfgSection;

extern char D_FE_001C1488[MAX_WORDS][WORD_SIZE];

extern const char *func_FE_041088(const char *line);
extern int func_FE_0410C8(const char *line);
extern void func_FE_0412B0(const char *line, int aux, char *token, int flag);
extern void func_FE_041DF0(CfgEntry *entries, int index, int wordCount, int aux);
extern void func_FE_042328(const char *line, int count, CfgEntry *entries, int aux);
extern char *strcpy(char *dst, const char *src);
extern int strcasecmp(const char *a, const char *b);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern unsigned int fptoui(float x);

#define CFG_ALLOC(size) ((size) ? _Alloc__6ApeMemUi10ApeMemPooli((size), 0, 16) : 0)

void func_FE_042490(const char *line, char *section, int count, CfgSection *sections, int aux)
{
    char token[WORD_SIZE];
    const char *p;
    int length;
    int i;
    int j;
    int k;
    int slot;
    int words;
    u32 size;

    p = func_FE_041088(line);
    func_FE_0410C8(p);
    if (*p == '[') {
        length = func_FE_0410C8(p);
        func_FE_0412B0(p, length, token, 1);
        section[0] = 0;
        strcpy(section, token);
        p = func_FE_041088(p + length);
    }
    if (*p == 0 || *p == '\n' || *p == '#') {
        return;
    }
    length = func_FE_0410C8(p);
    func_FE_0412B0(p, length, token, 1);

    for (i = 0; i < count; i++) {
        if (strcasecmp(section, sections[i].name) == 0) {
            sections[i].found = 1;
            if (sections[i].entries != 0) {
                if (sections[i].type == CFG_FIELDS) {
                    func_FE_042328(line, sections[i].entryCount, sections[i].entries, aux);
                    return;
                }
            } else if (sections[i].type == CFG_FIELDS) {
                return;
            }

            if (sections[i].entries == 0) {
                sections[i].entries = CFG_ALLOC(MAX_ENTRIES * sizeof(CfgEntry));
                sections[i].entryCount = 0;
                for (j = 0; j < MAX_ENTRIES; j++) {
                    sections[i].entries[j].name = 0;
                    sections[i].entries[j].type = sections[i].type;
                    sections[i].entries[j].isSet = 0;
                    sections[i].entries[j].memberCount = sections[i].memberCount;
                    sections[i].entries[j].minimum = sections[i].minimum;
                    sections[i].entries[j].maximum = sections[i].maximum;
                    if (sections[i].entries[j].type == CFG_INT) {
                        int *value = CFG_ALLOC(sizeof(int));
                        *value = (int)sections[i].minimum;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_UINT) {
                        unsigned int *value = CFG_ALLOC(sizeof(unsigned int));
                        *value = fptoui(sections[i].minimum);
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_FLOAT) {
                        float *value = CFG_ALLOC(sizeof(float));
                        *value = sections[i].minimum;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_BOOL) {
                        unsigned char *value = CFG_ALLOC(sizeof(unsigned char));
                        *value = 1;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_VECTOR) {
                        float *value = CFG_ALLOC(4 * sizeof(float));
                        value[0] = sections[i].minimum;
                        value[1] = sections[i].minimum;
                        value[2] = sections[i].minimum;
                        value[3] = sections[i].minimum;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_STRING) {
                        char **value = CFG_ALLOC(sizeof(char *));
                        *value = 0;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_INT_LIST) {
                        int **value = CFG_ALLOC(sizeof(int *));
                        *value = 0;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_UINT_LIST) {
                        unsigned int **value = CFG_ALLOC(sizeof(unsigned int *));
                        *value = 0;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_FLOAT_LIST) {
                        float **value = CFG_ALLOC(sizeof(float *));
                        *value = 0;
                        sections[i].entries[j].value = value;
                    } else if (sections[i].entries[j].type == CFG_STRING_LIST) {
                        char ***value = CFG_ALLOC(sizeof(char **));
                        *value = 0;
                        sections[i].entries[j].value = value;
                    } else {
                        sections[i].entries[j].value = 0;
                    }

                    if (sections[i].memberCount != 0) {
                        sections[i].entries[j].members = CFG_ALLOC(sections[i].memberCount * sizeof(CfgMember));
                        for (k = 0; k < sections[i].memberCount; k++) {
                            sections[i].entries[j].members[k].name = sections[i].members[k].name;
                            sections[i].entries[j].members[k].type = sections[i].members[k].type;
                            sections[i].entries[j].members[k].minimum = sections[i].members[k].minimum;
                            sections[i].entries[j].members[k].maximum = sections[i].members[k].maximum;
                            sections[i].entries[j].members[k].minimum = sections[i].members[k].minimum;
                            sections[i].entries[j].members[k].maximum = sections[i].members[k].maximum;
                            sections[i].entries[j].members[k].isSet = 0;
                            if (sections[i].entries[j].members[k].type == CFG_INT) {
                                int *value = CFG_ALLOC(sizeof(int));
                                *value = (int)sections[i].entries[j].members[k].minimum;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_UINT) {
                                unsigned int *value = CFG_ALLOC(sizeof(unsigned int));
                                *value = fptoui(sections[i].entries[j].members[k].minimum);
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_FLOAT) {
                                float *value = CFG_ALLOC(sizeof(float));
                                *value = sections[i].entries[j].members[k].minimum;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_BOOL) {
                                unsigned char *value = CFG_ALLOC(sizeof(unsigned char));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_VECTOR) {
                                float *value = CFG_ALLOC(4 * sizeof(float));
                                value[0] = sections[i].entries[j].members[k].minimum;
                                value[1] = sections[i].entries[j].members[k].minimum;
                                value[2] = sections[i].entries[j].members[k].minimum;
                                value[3] = sections[i].entries[j].members[k].minimum;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_STRING) {
                                char **value = CFG_ALLOC(sizeof(char *));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_INT_LIST) {
                                int **value = CFG_ALLOC(sizeof(int *));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_UINT_LIST) {
                                unsigned int **value = CFG_ALLOC(sizeof(unsigned int *));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_FLOAT_LIST) {
                                float **value = CFG_ALLOC(sizeof(float *));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else if (sections[i].entries[j].members[k].type == CFG_STRING_LIST) {
                                char ***value = CFG_ALLOC(sizeof(char **));
                                *value = 0;
                                sections[i].entries[j].members[k].value = value;
                            } else {
                                sections[i].entries[j].members[k].value = 0;
                            }
                        }
                    } else {
                        sections[i].entries[j].members = 0;
                    }
                }
            }

            for (slot = 0; slot < MAX_ENTRIES; slot++) {
                if (sections[i].entries[slot].name == 0) {
                    break;
                }
            }
            if (slot >= MAX_ENTRIES) {
                return;
            }

            size = length + 1;
            sections[i].entries[slot].name = CFG_ALLOC(size);
            if (sections[i].entries[slot].name == 0) {
                return;
            }
            memcpy(sections[i].entries[slot].name, token, size);
            sections[i].entryCount = slot + 1;

            words = 0;
            while (words < MAX_WORDS) {
                p = func_FE_041088(p + length);
                if (*p == 0 || *p == '\n' || *p == '#') {
                    break;
                }
                length = func_FE_0410C8(p);
                func_FE_0412B0(p, length, D_FE_001C1488[words], 1);
                words++;
            }
            func_FE_041DF0(sections[i].entries, slot, words, aux);
            return;
        }
    }
}
