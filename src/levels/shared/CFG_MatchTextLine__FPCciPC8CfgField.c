/* CFG_MatchTextLine__FPCciPC8CfgField -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Matches a config text line against a table of field names. Blank,
 * comment and section lines match nothing. Returns the index of the first
 * field whose name equals the line's key (case-insensitive), or -1.
 */

struct CfgField {
    const char *name;           /* 0x00 */
    char pad_04[0x20];          /* 0x04..0x23 */
};

extern const char *func_FE_041088(const char *line);
extern int func_FE_0410C8(const char *line);
extern void func_FE_0412B0(const char *line, int aux, char *token, int flag);
extern int strcasecmp(const char *a, const char *b);

int CFG_MatchTextLine__FPCciPC8CfgField(const char *line, int count, const struct CfgField *fields)
{
    char token[0x200];
    const char *p;
    int aux;
    int i;

    p = func_FE_041088(line);
    if (*p == 0 || *p == '\n' || *p == '#' || *p == '[') {
        return -1;
    }
    aux = func_FE_0410C8(p);
    func_FE_0412B0(p, aux, token, 1);
    for (i = 0; i < count; i++) {
        if (strcasecmp(token, fields[i].name) == 0) {
            return i;
        }
    }
    return -1;
}
