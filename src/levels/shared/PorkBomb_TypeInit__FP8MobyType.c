/* PorkBomb_TypeInit__FP8MobyType -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the ball physics shared by all pork bombs, registers their explosion
 * effects and loads their sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct BALLPHYSICS_Dispatcher {
    char pad_00[0x2C];
} BALLPHYSICS_Dispatcher;

typedef struct PorkBombPhysics {
    BALLPHYSICS_Dispatcher dispatcher; /* 0x00 */
    unsigned short queue[1];    /* 0x2C */
} PorkBombPhysics;

typedef struct BALLPHYSICS_Config BALLPHYSICS_Config;

extern PorkBombPhysics g_porkBomb_physics;
extern BALLPHYSICS_Config D_L03_003DA788;
extern SOUND_ASSET_HANDLE D_L03_003DA768[];
extern const unsigned int D_L03_002D7C18[];

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(BALLPHYSICS_Dispatcher *dispatcher, unsigned short *queue, int a, int b, int c, int d);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(BALLPHYSICS_Config *config);
extern void KABOOM_Register__F22KABOOM_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *ids, int count);

void PorkBomb_TypeInit__FP8MobyType(void *self)
{
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(&g_porkBomb_physics.dispatcher, g_porkBomb_physics.queue, 8, 2, 4, 8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(&D_L03_003DA788);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(0);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(1);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(2);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(3);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(4);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(5);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DA768, 0xCB4209CA, D_L03_002D7C18, 4);
}
