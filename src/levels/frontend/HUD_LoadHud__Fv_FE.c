/* HUD_LoadHud__Fv -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the main HUD file into its buffer, trying again until it opens, sets
 * up the widgets in it, clears a second work buffer unless a flag forbids it
 * and registers the front end's background texture.
 */

typedef struct HudHandle {
    unsigned char c[4];
} HudHandle;

extern unsigned char D_FE_000FB478;
extern unsigned char D_FE_000FB686;
extern void *HUD_G_WidgetBuffer;
extern char D_FE_0011E448[];
extern char D_FE_0011E458[];
extern HudHandle D_FE_001A17C0;
extern char D_FE_000F6810[0x4800];
extern char G_FrontendBak[];
extern char G_FRONTENDBAK_SIZE[];
extern int G_FrontEndBakId;

extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *data, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern HudHandle HUD_initWidgetBlock__FPUc(void *data);
extern int TEXMGR_LoadTextureFromMemory__FPvUibN32(void *data, unsigned int size, int a2, int a3, int a4, int a5);

/* Reads a whole HUD file, allocating its buffer the first time. Returns 0 when the file did not open. */
static __inline__ int *LoadHudFile(const char *name, void **buffer, unsigned int size)
{
    int *file = HIT_fopen_internal__FPCcT0(name, D_FE_0011E458);

    if (file != 0) {
        if (*buffer == 0) {
            *buffer = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
        }
        HIT_fread__FPvUiUiPi(*buffer, size, 1, file);
        HIT_fclose__FPi(file);
    }
    return file;
}

/* Keeps the flag set only while every file so far was found. */
static __inline__ void NoteFileLoaded(unsigned char *all_loaded, const int *file)
{
    *all_loaded = file ? *all_loaded != 0 : 0;
}

void HUD_LoadHud__Fv(void)
{
    D_FE_000FB478 = 1;
    do {
        D_FE_000FB478 = 1;
        NoteFileLoaded(&D_FE_000FB478, LoadHudFile(D_FE_0011E448, &HUD_G_WidgetBuffer, 0x20800));
    } while (!D_FE_000FB478);
    memset(&D_FE_001A17C0, 0, sizeof(D_FE_001A17C0));
    D_FE_001A17C0 = HUD_initWidgetBlock__FPUc(HUD_G_WidgetBuffer);
    if (D_FE_000FB686 == 0) {
        memset(D_FE_000F6810, 0, sizeof(D_FE_000F6810));
    }
    G_FrontEndBakId = TEXMGR_LoadTextureFromMemory__FPvUibN32(G_FrontendBak, (unsigned int)G_FRONTENDBAK_SIZE, 1, 0, 0, 0);
}
