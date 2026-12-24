/* Level08Fan_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the range of blossom mobys that can tangle a fan and looks up the
 * sounds of the fans.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyRef {
    Moby *moby;                     /* 0x00 */
} MobyRef;

extern MobyRef D_L22_0027D06C;
extern MobyRef D_L22_0027D070;
extern SOUND_ASSET_HANDLE D_L22_003C1F80;
extern SOUND_ASSET_HANDLE D_L22_003C1F88;
extern SOUND_ASSET_HANDLE D_L22_003C1F90;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Level08Fan_InitType__FP8MobyType(MobyType *self)
{
    MobyType *blossom = MOBY_GetType__FUi(0xC0078B95);

    D_L22_0027D06C.moby = blossom->mobys;
    D_L22_0027D070.moby = blossom->mobys + blossom->numMobys;
    LoadSound(&D_L22_003C1F80, 0x6DBE0EA3, 0xB6A27A7B);
    LoadSound(&D_L22_003C1F88, 0x6DBE0EA3, 0xBC0CBD13);
    LoadSound(&D_L22_003C1F90, 0x6DBE0EA3, 0xD4A8F9CB);
}
