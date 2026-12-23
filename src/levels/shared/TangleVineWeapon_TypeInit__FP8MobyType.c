/* TangleVineWeapon_TypeInit__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes whether a related moby type is loaded in this level and looks up the
 * weapon's sound.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];     /* 0x00 */
} SOUND_ASSET_HANDLE;

extern unsigned char D_L01_0026CAD0;
extern SOUND_ASSET_HANDLE D_L01_003B0D80;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void InitSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE handle;

    LOADER_FindSound__FUiUi(&handle, bank, id);
    *sound = handle;
}

void TangleVineWeapon_TypeInit__FP8MobyType(struct MobyType *type)
{
    if (MOBY_GetType__FUi(0xB4F8DFDF) != 0) {
        D_L01_0026CAD0 = 1;
    }
    InitSound(&D_L01_003B0D80, 0xAA2CD93E, 0x8FCE367C);
}
