/* GAMEMAP_UpdateLoadedControlTexture__FUiUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the control texture of a map when maps are shown for the level and the
 * texture is out of date. Returns 1 when the texture is ready. The results of
 * reading and closing the file are not checked.
 */

typedef struct ControlTexture {
    unsigned char data[0x2031C];
} ControlTexture;

extern unsigned char D_FE_000FB7FD;     /* control texture is out of date */
extern unsigned char D_FE_000FB7FE;     /* nothing is loaded while this is 0 */
extern const char D_FE_0011E458[];
extern const char D_FE_0011E700[];      /* "GUI/%s_ctrlfile.4bt" */
extern ControlTexture D_FE_00164FA0;

extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int level);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern const char *GAMEMAP_GetMapNameBase__FUiUi(unsigned int level, unsigned int map);
extern int sprintf(char *out, const char *format, ...);
extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *out, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);

static __inline__ int LoadControlTexture(const char *name)
{
    int *file = HIT_fopen_internal__FPCcT0(name, D_FE_0011E458);
    if (file != 0) {
        HIT_fread__FPvUiUiPi(&D_FE_00164FA0, sizeof(ControlTexture), 1, file);
        HIT_fclose__FPi(file);
        return 1;
    }
    return 0;
}

int GAMEMAP_UpdateLoadedControlTexture__FUiUi(unsigned int level, unsigned int map)
{
    char name[256];
    const char *mapName;
    int loaded;

    if (!GAMEMAP_HacksSayShowMap__FUi(level)) {
        return 0;
    }
    if (!GAMEMAP_ThisLevelHasMaps__FUi(level)) {
        return 0;
    }
    if (!D_FE_000FB7FE) {
        return 0;
    }
    if (!D_FE_000FB7FD) {
        return 1;
    }
    mapName = GAMEMAP_GetMapNameBase__FUiUi(level, map);
    sprintf(name, D_FE_0011E700, mapName);
    loaded = LoadControlTexture(name);
    if (loaded) {
        D_FE_000FB7FD = 0;
    }
    return loaded;
}
