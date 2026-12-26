/* CFG_WriteConfig__FPCciP8CfgGroupbT3 -- 1304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the config groups to a text file. Unless a full rewrite is asked for,
 * the old file is read first so that its comments and order are kept; fields
 * and groups it did not mention are added at the end. Returns 1 on success.
 */

typedef struct CfgField {
    const char *name;               /* 0x00 */
    char pad_04[0xC];
    unsigned char written;          /* 0x10 */
    char pad_11[0x13];
} CfgField;

typedef struct CfgGroup {
    const char *name;               /* 0x00 */
    CfgField *fields;               /* 0x04 */
    int fieldCount;                 /* 0x08 */
    char pad_0C[0xC];
    unsigned char written;          /* 0x18 */
    char pad_19[0xB];
} CfgGroup;

extern int D_FE_001C1484;
extern char D_FE_00124AF0[];
extern char D_FE_00124BD8[];
extern char D_FE_00124BE0[];
extern char D_FE_00124C38[];
extern char D_FE_00124C40[];
extern char D_FE_00124C48[];

extern unsigned int strlen(const char *s);
extern char *strcat(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern int strcasecmp(const char *a, const char *b);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);
extern int HIT_size__FPCc(const char *name);
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern char *HIT_fgets__FPciPi(char *line, int size, int *file);
extern int HIT_fprintf__FPiPCce(int *file, const char *format, ...);
extern int HIT_fclose__FPi(int *file);
extern const char *func_FE_041088(const char *line);
extern int func_FE_0410C8(const char *line);
extern int CFG_MatchTextLine__FPCcPcG8CfgGroup(const char *line, char *groupName, CfgGroup group);
extern void CFG_WriteField__FPcR8CfgField(char *text, CfgField *field);

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ void Release(char **ptr)
{
    if (*ptr != 0) {
        _Free__6ApeMemPv10ApeMemPool(*ptr, 0);
    }
}

int CFG_WriteConfig__FPCciP8CfgGroupbT3(const char *fileName, int groupCount, CfgGroup *groups, int unused, int rewrite)
{
    char groupName[0x200];
    char line[0x200];
    CfgGroup group;
    int ok = 0;
    int size = 0x204;
    int *file;
    char *text;
    int i;
    int j;

    groupName[0] = 0;
    for (i = 0; i < groupCount; i++) {
        size += 4 + strlen(groups[i].name);
        if (groups[i].fields != 0) {
            size += groups[i].fieldCount * 0x200;
        }
    }
    size += HIT_size__FPCc(fileName);
    text = Allocate(size);
    text[0] = 0;

    if (!rewrite) {
        file = HIT_fopen_easy__FPCcT0(fileName, D_FE_00124BE0);
        if (file != 0) {
            strncpy(groupName, D_FE_00124AF0, 8);
            D_FE_001C1484 = 1;
            while (HIT_fgets__FPciPi(line, 0x200, file) != 0) {
                int field;

                for (i = 0; i < groupCount; i++) {
                    if (strcasecmp(groupName, groups[i].name) == 0) {
                        break;
                    }
                }
                if (i < groupCount) {
                    group = groups[i];
                    field = CFG_MatchTextLine__FPCcPcG8CfgGroup(line, groupName, group);
                } else {
                    field = -1;
                }
                if (field == -2) {
                    const char *rest;

                    if (i < groupCount) {
                        for (j = 0; j < groups[i].fieldCount; j++) {
                            if (!groups[i].fields[j].written) {
                                CFG_WriteField__FPcR8CfgField(text, &groups[i].fields[j]);
                            }
                        }
                        groups[i].written = 1;
                    }
                    strcat(text, D_FE_00124C38);
                    strcat(text, groupName);
                    strcat(text, D_FE_00124C40);
                    rest = func_FE_041088(line);
                    rest += func_FE_0410C8(rest);
                    for (i = 0; i < groupCount; i++) {
                        if (strcasecmp(groupName, groups[i].name) == 0) {
                            break;
                        }
                    }
                    if (i < groupCount) {
                        group = groups[i];
                        field = CFG_MatchTextLine__FPCcPcG8CfgGroup(rest, groupName, group);
                    } else {
                        field = -1;
                    }
                }
                if (field < 0) {
                    strcat(text, line);
                } else {
                    CFG_WriteField__FPcR8CfgField(text, &groups[i].fields[field]);
                }
                D_FE_001C1484++;
            }
        }
    }

    for (i = 0; i < groupCount; i++) {
        if ((!groups[i].written || rewrite) && groups[i].fields != 0) {
            strcat(text, D_FE_00124C38);
            strcat(text, groups[i].name);
            strcat(text, D_FE_00124C40);
            for (j = 0; j < groups[i].fieldCount; j++) {
                if (!groups[i].fields[j].written || rewrite) {
                    CFG_WriteField__FPcR8CfgField(text, &groups[i].fields[j]);
                }
            }
        }
    }

    strcat(text, D_FE_00124BD8);
    i = strlen(text);
    while (i > 0 && text[i] != '\n') {
        i--;
    }
    if (i > 0) {
        i++;
    }
    text[i] = 0;

    file = HIT_fopen_easy__FPCcT0(fileName, D_FE_00124BE0);
    if (file != 0) {
        HIT_fprintf__FPiPCce(file, D_FE_00124C48, text);
        ok = 1;
    }
    Release(&text);
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return ok;
}
