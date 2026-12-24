/* SecurityLaserController_TypeInit__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the alarm sound of the security laser controllers and reserves the
 * particle and drawing memory they need.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L01_003B0A98;
extern const unsigned int D_L01_002ADB80[];

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
                                                             unsigned int bank,
                                                             const unsigned int *ids, int count);
extern void PAR_ReserveMemory__Fi(int size);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int a, unsigned int b, unsigned int c);

void SecurityLaserController_TypeInit__FP8MobyType(void *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003B0A98, 0x89EC6BAB, D_L01_002ADB80, 1);
    PAR_ReserveMemory__Fi(0x80000);
    DRAW_ReserveMemory__FUiUiUi(0, 0x80000, 0);
}
