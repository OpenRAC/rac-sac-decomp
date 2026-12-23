/* GLOBALWAD_LoadPlayerWad__F13PlayerWadType -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces the resident player archive with the one of the given type and loads its
 * sound banks; the archive's size is read from its header the first time.
 */

typedef enum PlayerWadType {
    PLAYERWAD_NONE = 0,
    PLAYERWAD_SINGLEPLAYER = 1
} PlayerWadType;

typedef struct WAD_HEADER {
    char pad_00[0x40];
    int size; /* 0x40 */
    char pad_44[0x7C];
} WAD_HEADER;

typedef struct McpGlobals {
    char pad_00[0x40];
    PlayerWadType playerWadType; /* 0x40 */
    int unk_44;
    int singlePlayerWadSize;     /* 0x48 */
    char pad_4C[0x10];
    WAD_HEADER *playerWad;       /* 0x5C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *p;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern const char D_FE_00124CA0[];
extern const char D_FE_00125020[]; /* "System/GlobalWad/SINGLEPLAYER.WAD" */
extern void GLOBALWAD_ReleasePlayerWad__Fv(void);
extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int WAD_Load__FPCcP10WAD_HEADER(const char *name, WAD_HEADER *wad);
extern void LOADER_LoadSoundBanks__FP10WAD_HEADER(WAD_HEADER *wad);

int GLOBALWAD_LoadPlayerWad__F13PlayerWadType(PlayerWadType type)
{
    const char *name;
    int *size;

    if (g_pMcpGlobals.p->playerWadType == type) {
        return 1;
    }
    GLOBALWAD_ReleasePlayerWad__Fv();
    name = 0;
    size = 0;
    if (type == PLAYERWAD_SINGLEPLAYER) {
        name = D_FE_00125020;
        size = &g_pMcpGlobals.p->singlePlayerWadSize;
    }
    if (*size == 0) {
        WAD_HEADER header;
        int *file = HIT_fopen_internal__FPCcT0(name, D_FE_00124CA0);

        if (file == 0) {
            return 0;
        }
        if (HIT_fread__FPvUiUiPi(&header, sizeof(header), 1, file) != 1) {
            HIT_fclose__FPi(file);
            return 0;
        }
        HIT_fclose__FPi(file);
        *size = header.size + sizeof(header);
    }
    g_pMcpGlobals.p->playerWad = *size ? _Alloc__6ApeMemUi10ApeMemPooli(*size, 0, 16) : 0;
    if (g_pMcpGlobals.p->playerWad == 0) {
        return 0;
    }
    if (!WAD_Load__FPCcP10WAD_HEADER(name, g_pMcpGlobals.p->playerWad)) {
        return 0;
    }
    LOADER_LoadSoundBanks__FP10WAD_HEADER(g_pMcpGlobals.p->playerWad);
    g_pMcpGlobals.p->playerWadType = type;
    return 1;
}
