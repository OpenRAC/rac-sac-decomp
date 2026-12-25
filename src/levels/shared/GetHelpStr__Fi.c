/* GetHelpStr__Fi -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a help text by its key in the help text table. Returns a fixed string
 * when the key is unknown or the table is not usable.
 * The prefix flag is tested twice in a row, for the first entry and for the size.
 */

typedef struct LocDbase {
    char *entries;                  /* 0x00 */
    char pad_04[4];
    unsigned char valid;            /* 0x08 */
    char pad_09[3];
    unsigned char language;         /* 0x0C */
    char pad_0D[3];
    unsigned int count;             /* 0x10 */
    unsigned char hasPrefix;        /* 0x14 */
    unsigned char hasExtra;         /* 0x15 */
    unsigned char isSigned;         /* 0x16 */
} LocDbase;

extern LocDbase G_HelpLocDbase;
extern char g_UndefString[];
extern char g_LocDbaseBadFormat[];
extern char g_LocDbaseNotInited[];
extern int LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(LocDbase *dbase, unsigned char lang);
extern char D_L01_0027E2A8[];

char *GetHelpStr__Fi(int key)
{
    char *entry;
    unsigned int size;
    unsigned int i;

    if (key != 0) {
        if (G_HelpLocDbase.valid == 0) {
            return g_LocDbaseBadFormat;
        }
        if (G_HelpLocDbase.count == 0 ||
            !LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(&G_HelpLocDbase, G_HelpLocDbase.language)) {
            return g_LocDbaseNotInited;
        }
        if (G_HelpLocDbase.isSigned && key >= 0) {
            return D_L01_0027E2A8;
        }
        entry = G_HelpLocDbase.entries;
        if (G_HelpLocDbase.hasPrefix) {
            entry += 4;
        }
        size = 8;
        if (G_HelpLocDbase.hasExtra) {
            size = 12;
        }
        if (G_HelpLocDbase.hasPrefix) {
            size += 4;
        }
        for (i = 0; i < G_HelpLocDbase.count; i++) {
            if (*(int *)entry == key) {
                return *(char **)(entry + 4);
            }
            entry += size;
        }
    }
    return g_UndefString;
}
