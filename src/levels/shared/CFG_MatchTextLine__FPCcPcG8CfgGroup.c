/* CFG_MatchTextLine__FPCcPcG8CfgGroup -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Matches a config text line against a group. A section line stores its name and
 * returns -2; a field line returns the index of the field, or -1 without a match.
 */

typedef struct CfgField CfgField;

typedef struct CfgGroup {
    const char *name;           /* 0x00 */
    CfgField *fields;           /* 0x04 */
    int fieldCount;             /* 0x08 */
    int unk_0C;                 /* 0x0C */
    char pad_10[0x04];          /* 0x10 */
    int unk_14;                 /* 0x14 */
    char pad_18[0x0C];          /* 0x18 */
} CfgGroup;

extern const char *func_FE_041088(const char *line);
extern int func_FE_0410C8(const char *line);
extern void func_FE_0412B0(const char *line, int aux, char *token, int flag);
extern char *strcpy(char *dst, const char *src);
extern int CFG_MatchTextLine__FPCciPC8CfgField(const char *line, int count, const CfgField *fields);

int CFG_MatchTextLine__FPCcPcG8CfgGroup(const char *line, char *section, CfgGroup group)
{
    int index = -1;
    char token[0x200];
    const char *p = func_FE_041088(line);

    func_FE_0410C8(p);
    if (*p == '[') {
        int length = func_FE_0410C8(p);

        func_FE_0412B0(p, length, token, 1);
        section[0] = 0;
        strcpy(section, token);
        func_FE_041088(p + length);
        return -2;
    }
    if (*p == 0 || *p == '\n' || *p == '#')
        return index;
    func_FE_0412B0(p, func_FE_0410C8(p), token, 1);
    if (group.fields != 0 && group.unk_0C == -1)
        return CFG_MatchTextLine__FPCciPC8CfgField(line, group.fieldCount, group.fields);
    return index;
}
