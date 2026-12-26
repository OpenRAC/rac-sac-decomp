/* GetStr__Fi -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks a text up by its number, first in the texts of the game and then in those of
 * the help. Returns a fixed text when the number is zero or the texts of the game
 * are not ready or do not hold it.
 *
 * The retail code also searches the second list with the end of the first one as its
 * start and the count of the first one as its length, so it reads past the end of
 * that list.
 */

typedef struct LocDbase {
    char *entries;                  /* 0x00 */
    char pad_04[4];
    unsigned char valid;            /* 0x08 */
    char pad_09[3];
    unsigned char language;         /* 0x0C */
    char pad_0D[3];
    unsigned int count;             /* 0x10 */
    unsigned char hasHeader;        /* 0x14 */
    unsigned char hasExtra;         /* 0x15 */
    unsigned char byRequest;        /* 0x16 */
} LocDbase;

extern LocDbase G_MainLocDbase;
extern LocDbase G_HelpLocDbase;
extern char g_UndefString[];
extern char g_LocDbaseBadFormat[];
extern char g_LocDbaseNotInited[];
extern char D_L01_0027E2B8[];
extern int LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(LocDbase *t, unsigned char lang);

char *GetStr__Fi(int key)
{
    char *entry;
    unsigned int i;

    if (key == 0)
        return g_UndefString;
    if (G_MainLocDbase.valid == 0)
        return g_LocDbaseBadFormat;
    if (G_MainLocDbase.count == 0 ||
        LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(&G_MainLocDbase, G_MainLocDbase.language) == 0)
        return g_LocDbaseNotInited;
    if (G_MainLocDbase.byRequest != 0) {
        if (key < 0)
            return D_L01_0027E2B8;
        key = -key;
    }
    entry = G_MainLocDbase.entries;
    if (G_MainLocDbase.hasHeader)
        entry += 4;
    for (i = 0; i < G_MainLocDbase.count; i++) {
        if (*(int *)entry == key)
            return *(char **)(entry + 4);
        if (G_MainLocDbase.hasExtra)
            entry += 12;
        else
            entry += 8;
        if (G_MainLocDbase.hasHeader)
            entry += 4;
    }
    {
        int size = 8;
        unsigned int left = G_MainLocDbase.count;
        int value = *(int *)entry;

        if (G_HelpLocDbase.hasExtra)
            size = 12;
        if (G_HelpLocDbase.hasHeader)
            size += 4;
        do {
            int current = value;

            entry += size;
            value = *(int *)entry;
            if (current == key)
                return *(char **)(entry - size + 4);
        } while (--left != 0);
    }
    return g_UndefString;
}
