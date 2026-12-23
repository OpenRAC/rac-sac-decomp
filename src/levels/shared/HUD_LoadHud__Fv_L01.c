/* HUD_LoadHud__Fv -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the main HUD file into its buffer, trying again until it opens, sets
 * up the widgets in it and clears a second work buffer unless a flag forbids it.
 *
 * Adapted from rac-sac-decomp src/levels/frontend/HUD_LoadHud__Fv_FE.c.
 */

typedef struct HudHandle {
    unsigned char c[4];
} HudHandle;

extern unsigned char D_L01_0025C6A0;
extern unsigned char D_L01_0025CA8E;
extern void *HUD_G_WidgetBuffer;
extern char D_L01_0029FAD0[];
extern char D_L01_0029F5C0[];
extern HudHandle D_L01_00392D80;
extern char D_L01_00257A40[0x4800];

extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *data, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern HudHandle HUD_initWidgetBlock__FPUc(void *data);

/* Reads a whole HUD file, allocating its buffer the first time. Returns 0 when the file did not open. */
static __inline__ int *LoadHudFile(const char *name, void **buffer, unsigned int size)
{
    int *file = HIT_fopen_internal__FPCcT0(name, D_L01_0029F5C0);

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
    D_L01_0025C6A0 = 1;
    do {
        D_L01_0025C6A0 = 1;
        NoteFileLoaded(&D_L01_0025C6A0, LoadHudFile(D_L01_0029FAD0, &HUD_G_WidgetBuffer, 0x20800));
    } while (!D_L01_0025C6A0);
    memset(&D_L01_00392D80, 0, sizeof(D_L01_00392D80));
    D_L01_00392D80 = HUD_initWidgetBlock__FPUc(HUD_G_WidgetBuffer);
    if (D_L01_0025CA8E == 0) {
        memset(D_L01_00257A40, 0, sizeof(D_L01_00257A40));
    }
}
