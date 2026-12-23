/* RoboRatchet_TypeInit__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the decay factor of the robot Ratchet's movement from its damping and
 * looks up its sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FinalBossMovementConfig {
    char pad_00[0xC];
    float damping;                  /* 0x0C */
    float decay;                    /* 0x10 */
} FinalBossMovementConfig;

extern FinalBossMovementConfig D_L30_0025DF40;
extern SOUND_ASSET_HANDLE g_rrSoundHandle[5];
extern const unsigned int D_L30_00299878[5];
extern float expf(float x);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
    unsigned int bank, const unsigned int *ids, int count);

void RoboRatchet_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L30_0025DF40.decay = expf(-D_L30_0025DF40.damping);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_rrSoundHandle, 0x701158C1, D_L30_00299878, 5);
}
