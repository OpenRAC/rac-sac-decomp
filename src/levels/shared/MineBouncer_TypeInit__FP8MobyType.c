/* MineBouncer_TypeInit__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the ball-physics dispatcher of the bouncer mines, refreshes their
 * physics configuration, looks up their sound and registers a firecracker.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

/* The dispatcher, followed by the queue entries it is given. */
typedef struct BALLPHYSICS_Dispatcher {
    char pad_00[0x2C];
    unsigned short entries[16];     /* 0x2C */
} BALLPHYSICS_Dispatcher;

struct BALLPHYSICS_Config;
struct MobyType;

extern BALLPHYSICS_Dispatcher g_mBouncer_physics;
extern struct BALLPHYSICS_Config D_L03_00295E50;
extern SOUND_ASSET_HANDLE D_L03_003DA6F0;
extern const unsigned int D_L03_002D7768[];

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(
    BALLPHYSICS_Dispatcher *dispatcher, unsigned short *entries, int first, int other, int second,
    int extra);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(struct BALLPHYSICS_Config *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out,
    unsigned int id, const unsigned int *list, int count);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void MineBouncer_TypeInit__FP8MobyType(struct MobyType *type)
{
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(&g_mBouncer_physics,
        g_mBouncer_physics.entries, 16, 2, 4, 8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(&D_L03_00295E50);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L03_003DA6F0,
        0xB4E75070, D_L03_002D7768, 1);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
}
