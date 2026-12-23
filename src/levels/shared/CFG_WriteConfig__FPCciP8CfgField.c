/* CFG_WriteConfig__FPCciP8CfgField -- 800 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rewrites a configuration file: the lines that match a field are replaced by
 * its current value, other lines are kept and new fields go to the front.
 * Returns whether the file could be written.
 */

typedef struct CfgAttr CfgAttr;

typedef struct CfgField {
    const char *name;       /* 0x00 */
    void *data;             /* 0x04 */
    int count;              /* 0x08 */
    int type;               /* 0x0C */
    unsigned char written;  /* 0x10 */
    char pad_11[3];
    CfgAttr *attrs;         /* 0x14 */
    int attrCount;          /* 0x18 */
    char pad_1C[8];
} CfgField;                 /* 0x24 */

extern unsigned int strlen(const char *s);
extern char *strcat(char *dst, const char *src);
extern int strncasecmp(const char *a, const char *b, unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern int HIT_size__FPCc(const char *name);
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fclose__FPi(int *file);
extern int HIT_ferror__FPi(int *file);
extern int HIT_feof__FPi(int *file);
extern char *HIT_fgets__FPciPi(char *line, int size, int *file);
extern int HIT_fprintf__FPiPCce(int *file, const char *format, ...);
extern int CFG_MatchTextLine__FPCciPC8CfgField(const char *line, int count, const CfgField *fields);
extern void CFG_WriteField__FPcR8CfgField(char *text, CfgField *field);

extern const char D_FE_00124AE8[];
extern const char D_FE_00124B98[]; /* "#A portion of this config file was written by an automated" */
extern const char D_FE_00124BD8[];
extern const char D_FE_00124BE0[];
extern const char D_FE_00124BE8[];
extern int D_FE_001C1484;          /* line being parsed */

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ char *CreateText(unsigned int size)
{
    char *text = Allocate(size);

    text[0] = 0;
    return text;
}

static __inline__ void Free(void *memory)
{
    if (memory != 0) {
        _Free__6ApeMemPv10ApeMemPool(memory, 0);
    }
}

/* Cuts the text after its last line break. */
#define TRIM_LAST_LINE(text, i)                 \
    {                                           \
        i = strlen(text);                       \
        while (i > 0 && (text)[i] != '\n') {    \
            i--;                                \
        }                                       \
        if (i > 0) {                            \
            i++;                                \
        }                                       \
        (text)[i] = 0;                          \
    }

unsigned char CFG_WriteConfig__FPCciP8CfgField(const char *name, int count, CfgField *fields)
{
    char line[0x200];
    int written = 0;
    int size = 0x204;
    char *added;
    char *kept;
    int *file;
    int i;

    for (i = 0; i < count; i++) {
        size += strlen(fields[i].name) + 4;
        size += (fields[i].count + fields[i].attrCount * 2) * 0x200;
    }
    added = CreateText(size);
    kept = CreateText(HIT_size__FPCc(name) + 0x204);

    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124AE8);
    if (file != 0) {
        for (D_FE_001C1484 = 1; HIT_fgets__FPciPi(line, sizeof(line), file) != 0; D_FE_001C1484++) {
            int index = CFG_MatchTextLine__FPCciPC8CfgField(line, count, fields);

            if (index < 0) {
                if (strncasecmp(line, D_FE_00124B98, 0x3A) != 0) {
                    strcat(kept, line);
                }
            } else if (!fields[index].written) {
                CFG_WriteField__FPcR8CfgField(kept, &fields[index]);
            }
            if (HIT_ferror__FPi(file) || HIT_feof__FPi(file)) {
                break;
            }
        }
        HIT_fclose__FPi(file);
    }
    for (i = 0; i < count; i++) {
        if (!fields[i].written) {
            CFG_WriteField__FPcR8CfgField(added, &fields[i]);
        }
    }
    strcat(added, D_FE_00124BD8);
    TRIM_LAST_LINE(added, i);
    strcat(kept, D_FE_00124BD8);
    TRIM_LAST_LINE(kept, i);

    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124BE0);
    if (file != 0) {
        HIT_fprintf__FPiPCce(file, D_FE_00124BE8, added, kept);
        written = 1;
    }
    Free(kept);
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return written;
}
