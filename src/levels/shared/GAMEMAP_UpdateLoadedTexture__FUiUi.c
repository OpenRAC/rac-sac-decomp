/* GAMEMAP_UpdateLoadedTexture__FUiUi -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the textures that hide and reveal the given map of a level, keeps pointers to
 * their pixels, and sets the two fog colours in the palette of the hiding texture.
 * A map can also come as a TGA file, but the function that reads one always answers 0 here
 * and leaves no instruction: the retail code only builds the two names, which nothing
 * reads, and keeps the answer. It returns 0 in every case and tests that value before it
 * would clear the flag of a pending load.
 *
 * The function that fetches the pixels asks again whether there is a texture, which its caller
 * has just asked. The compiler removes this second test; what shows it is the test of the answer
 * that is always 0, which the compiler would remove as well without it.
 */

struct AglTexture;
struct DrawObjManager;

typedef struct MapTextures {
    char pad_000[0x320];
    unsigned int hiddenTexture;         /* 0x320 */
    unsigned int revealTexture;         /* 0x324 */
    int unk_328;                        /* 0x328 */
    unsigned char *hiddenPixels;        /* 0x32C */
    unsigned char *revealPixels;        /* 0x330 */
    int hiddenColorIndex;               /* 0x334 */
    int revealedColorIndex;             /* 0x338 */
} MapTextures;

typedef struct tGAMEMAP_Memory {
    char pixels[0x40000];               /* 0x00000 */
    MapTextures textures;               /* 0x40000 */
} tGAMEMAP_Memory;

extern tGAMEMAP_Memory GAMEMAP_g_Memory;
extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
/* the textures are out of date */
extern unsigned char D_FE_000FB7FC;
/* nothing is loaded while this is 0 */
extern unsigned char D_FE_000FB7FE;
/* the names of the TGA and BMP files of the two textures */
extern const char D_FE_0011E718[];
extern const char D_FE_0011E730[];
extern const char D_FE_0011E748[];
extern const char D_FE_0011E760[];
extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int level);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern const char *GAMEMAP_GetMapNameBase__FUiUi(unsigned int level, unsigned int map);
extern int GAMEMAP_UpdateLoadedControlTexture__FUiUi(unsigned int level, unsigned int map);
extern int GAMEMAP_FindColorIndexFromRevealMap__FUi(unsigned int color);
extern int sprintf(char *out, const char *format, ...);
extern unsigned int LoadMapHiddenTexture__14DrawObjManagerPCc(struct DrawObjManager *self, const char *name);
extern unsigned int LoadMapRevealTexture__14DrawObjManagerPCc(struct DrawObjManager *self, const char *name);
extern unsigned char *TEXMGR_GetPtrToBitmapData__FUi(unsigned int texture);
extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int id);
extern unsigned int *GetPalettePtr__10AglTexture(struct AglTexture *self);

static __inline__ tGAMEMAP_Memory *GetMemory(void)
{
    return &GAMEMAP_g_Memory;
}

static __inline__ unsigned char *GetPixels(unsigned int texture)
{
    if (texture != 0) {
        return TEXMGR_GetPtrToBitmapData__FUi(texture);
    }
    return 0;
}

static __inline__ void LoadHidden(MapTextures *textures, char *name, const char *mapName)
{
    textures->hiddenPixels = 0;
    sprintf(name, D_FE_0011E730, mapName);
    textures->hiddenTexture = LoadMapHiddenTexture__14DrawObjManagerPCc(_14DrawObjManager$s_singletonInstance, name);
    if (textures->hiddenTexture != 0) {
        textures->hiddenPixels = GetPixels(textures->hiddenTexture);
    }
}

static __inline__ void LoadReveal(MapTextures *textures, char *name, const char *mapName)
{
    textures->revealPixels = 0;
    sprintf(name, D_FE_0011E760, mapName);
    textures->revealTexture = LoadMapRevealTexture__14DrawObjManagerPCc(_14DrawObjManager$s_singletonInstance, name);
    if (textures->revealTexture != 0) {
        textures->revealPixels = GetPixels(textures->revealTexture);
    }
}

/* A TGA file is never read in this build: always answers 0. */
static __inline__ int LoadTga(const char *name)
{
    return 0;
}

int GAMEMAP_UpdateLoadedTexture__FUiUi(unsigned int level, unsigned int map)
{
    char name[256];
    const char *mapName;
    int loaded;
    int hidden;
    MapTextures *textures;

    if (!GAMEMAP_HacksSayShowMap__FUi(level)) {
        return 0;
    }
    if (!GAMEMAP_ThisLevelHasMaps__FUi(level)) {
        return 0;
    }
    if (!D_FE_000FB7FE) {
        return 0;
    }
    mapName = GAMEMAP_GetMapNameBase__FUiUi(level, map);
    sprintf(name, D_FE_0011E718, mapName);
    hidden = LoadTga(name);
    if (!hidden) {
        LoadHidden(&GetMemory()->textures, name, mapName);
    }
    sprintf(name, D_FE_0011E748, mapName);
    textures = &GetMemory()->textures;
    loaded = LoadTga(name);
    if (!loaded) {
        LoadReveal(textures, name, mapName);
    }
    loaded &= hidden;
    GAMEMAP_UpdateLoadedControlTexture__FUiUi(level, map);
    if (textures->hiddenTexture != 0 && textures->revealTexture != 0) {
        unsigned int *palette = GetPalettePtr__10AglTexture(GetTextureID__14DrawObjManagerUi(textures->hiddenTexture));

        textures->hiddenColorIndex = GAMEMAP_FindColorIndexFromRevealMap__FUi(0x7F19C2E5);
        textures->revealedColorIndex = GAMEMAP_FindColorIndexFromRevealMap__FUi(0x7F00FF00);
        palette[9] = 0x7F19C2E5;
        palette[10] = 0x7F00FF00;
    } else {
        GAMEMAP_g_Memory.textures.hiddenColorIndex = 0;
        GAMEMAP_g_Memory.textures.revealedColorIndex = 0;
    }
    if (loaded) {
        D_FE_000FB7FC = 0;
    }
    return loaded;
}
