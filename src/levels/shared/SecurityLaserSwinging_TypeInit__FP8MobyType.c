/* SecurityLaserSwinging_TypeInit__FP8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the laser beams up for the swinging security lasers and finds their humming
 * and breaking sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L01_003B0AA0;
extern SOUND_ASSET_HANDLE D_L01_003B0AA8;

extern void SecurityLaserBeam_Init__Fv(void);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void SecurityLaserSwinging_TypeInit__FP8MobyType(void *type)
{
    SecurityLaserBeam_Init__Fv();
    LoadSound(&D_L01_003B0AA0, 0x89EC6BAB, 0xC757D009);
    LoadSound(&D_L01_003B0AA8, 0x89EC6BAB, 0x953EC4EE);
}
