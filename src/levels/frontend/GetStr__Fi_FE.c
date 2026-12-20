/* GetStr__Fi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the name string for a key in the loaded localisation table,
 * negating the key when the table is signed; returns fixed fallback strings
 * when the key is zero or the table is missing, bad or not initialised.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1324B0.c.
 */
typedef struct {
    char *f0;
    char pad4[4];
    unsigned char f8;
    char pad9[3];
    unsigned char fC;
    char padD[3];
    unsigned int f10;
    unsigned char f14;
    unsigned char f15;
    unsigned char f16;
} LocDbase;

extern LocDbase G_MainLocDbase;
extern char g_UndefString[];
extern char g_LocDbaseBadFormat[];
extern char g_LocDbaseNotInited[];
extern char D_FE_00108880[];
extern int LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(LocDbase *t, unsigned char lang);

char *GetStr__Fi(int key)
{
    char *p;
    unsigned int i;

    if (key == 0)
        return g_UndefString;
    if (G_MainLocDbase.f8 == 0)
        return g_LocDbaseBadFormat;
    if (G_MainLocDbase.f10 == 0 ||
        LOCDBASE_IsThisLanguageInitialized__FP14tLOCDBASE_DATAUc(&G_MainLocDbase, G_MainLocDbase.fC) == 0)
        return g_LocDbaseNotInited;
    if (G_MainLocDbase.f16 != 0) {
        if (key < 0)
            return D_FE_00108880;
        key = -key;
    }
    p = G_MainLocDbase.f0;
    if (G_MainLocDbase.f14)
        p += 4;
    for (i = 0; i < G_MainLocDbase.f10; i++) {
        if (*(int *)p == key)
            return *(char **)(p + 4);
        if (G_MainLocDbase.f15)
            p += 12;
        else
            p += 8;
        if (G_MainLocDbase.f14)
            p += 4;
    }
    return g_UndefString;
}
