/* OmniKeyLock_TypeInit__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the lock type up: notes whether the level holds no moby of one other
 * type, and looks up the two lock sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x3C];
    int numMobys;               /* 0x3C */
} MobyType;

extern unsigned char D_L04_0028AAC8;
extern struct SOUND_ASSET_HANDLE D_L04_003D1508[];
extern const unsigned int D_L04_002CDFB0[];

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void OmniKeyLock_TypeInit__FP8MobyType(MobyType *self)
{
    MobyType *other;

    D_L04_0028AAC8 = 0;
    other = MOBY_GetType__FUi(0xE0A98471);
    if (other == 0 || other->numMobys == 0)
        D_L04_0028AAC8 = 1;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L04_003D1508, 0xD9356FC6, D_L04_002CDFB0, 2);
}
