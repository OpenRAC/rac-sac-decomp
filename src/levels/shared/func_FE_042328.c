/* func_FE_042328 -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Parses one line of a configuration file: looks its first token up in the
 * table of settings, splits the rest into arguments and applies the setting.
 */

typedef struct Setting {
    const char *name;               /* 0x00 */
    char pad_04[0x20];
} Setting;

extern char D_FE_001C1488[256][0x200];
extern const char *func_FE_041088(const char *line);
extern int func_FE_0410C8(const char *line);
extern void func_FE_0412B0(const char *line, int length, char *token, int flag);
extern void func_FE_041DF0(const Setting *settings, int index, int argumentCount, void *context);
extern int strcasecmp(const char *a, const char *b);

void func_FE_042328(const char *line, int count, const Setting *settings, void *context)
{
    char name[0x200];
    const char *cursor;
    int length;
    int i;

    cursor = func_FE_041088(line);
    if (*cursor == '\0' || *cursor == '\n' || *cursor == '#' || *cursor == '[')
        return;
    length = func_FE_0410C8(cursor);
    func_FE_0412B0(cursor, length, name, 1);
    for (i = 0; i < count; i++) {
        if (strcasecmp(name, settings[i].name) == 0) {
            int arguments;

            for (arguments = 0; arguments < 256; arguments++) {
                cursor = func_FE_041088(cursor + length);
                if (*cursor == '\0' || *cursor == '\n' || *cursor == '#')
                    break;
                length = func_FE_0410C8(cursor);
                func_FE_0412B0(cursor, length, D_FE_001C1488[arguments], 1);
            }
            func_FE_041DF0(settings, i, arguments, context);
            return;
        }
    }
}
