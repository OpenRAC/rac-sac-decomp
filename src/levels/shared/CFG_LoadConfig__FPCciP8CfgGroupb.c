/* CFG_LoadConfig__FPCciP8CfgGroupb -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Parses a configuration file line by line into the given groups, reading small
 * files through a memory buffer, then trims each grown field list to its size.
 * Returns whether the file was read without errors.
 */

typedef struct CfgGroup {
    const char *name;        /* 0x00 */
    void *fields;            /* 0x04 */
    int fieldCount;          /* 0x08 */
    int capacity;            /* 0x0C */
    char pad_10[8];
    unsigned char dynamic;   /* 0x18 */
    char pad_19[0xB];
} CfgGroup;                  /* 0x24 */

extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern unsigned int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern int HIT_ferror__FPi(int *file);
extern char *HIT_fgets__FPciPi(char *line, int size, int *file);
extern char *BUF_fgets__FPciPPUcPUi(char *line, int size, unsigned char **buffer, unsigned int *left);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern void func_FE_042490(char *line, char *groupName, int count, CfgGroup *groups, int flag);

extern const char D_FE_00124AE8[];
extern const char D_FE_00124AF0[]; /* "default" */
extern unsigned char D_FE_001BF480[0x2000];
extern const char *D_FE_001C1480;  /* name of the file being parsed */
extern int D_FE_001C1484;          /* line being parsed */

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

unsigned char CFG_LoadConfig__FPCciP8CfgGroupb(const char *name, int count, CfgGroup *groups, int flag)
{
    char groupName[0x200];
    char line[0x200];
    unsigned char *buffer = D_FE_001BF480;
    unsigned int left;
    int inMemory = 0;
    int loaded = 0;
    int *file;
    int i;

    groupName[0] = 0;
    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124AE8);
    if (file != 0) {
        D_FE_001C1480 = name;
        left = HIT_fread__FPvUiUiPi(buffer, 1, sizeof(D_FE_001BF480), file);
        if (left < sizeof(D_FE_001BF480)) {
            inMemory = 1;
        } else {
            HIT_fclose__FPi(file);
            HIT_fopen_easy__FPCcT0(name, D_FE_00124AE8);
            left = 0;
        }
        strncpy(groupName, D_FE_00124AF0, 8);
        for (D_FE_001C1484 = 1; inMemory ? BUF_fgets__FPciPPUcPUi(line, sizeof(line), &buffer, &left) != 0
                                         : HIT_fgets__FPciPi(line, sizeof(line), file) != 0;
             D_FE_001C1484++) {
            func_FE_042490(line, groupName, count, groups, flag);
        }
        if (!HIT_ferror__FPi(file)) {
            for (i = 0; i < count; i++) {
                if (groups[i].dynamic && groups[i].fields != 0 && groups[i].capacity != -1) {
                    unsigned int size = groups[i].fieldCount * 0x24;
                    void *fields = Allocate(size);

                    memcpy(fields, groups[i].fields, size);
                    _Free__6ApeMemPv10ApeMemPool(groups[i].fields, 0);
                    groups[i].fields = fields;
                }
            }
            loaded = 1;
        }
    }
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return loaded;
}
