/* Lvl05CardGameController_Shock__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the object an electric shock with the card game's settings and plays its sound.
 * The sound handle that the last call returns is not used.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct MobyShockedConfig MobyShockedConfig;

extern const char D_L15_00298B60[];
extern SOUND_ASSET_HANDLE D_L15_0039B0C0[8];

extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby,
    const MobyShockedConfig *config, float damage, unsigned int flags, PLAYER *player, int strength, Moby *source,
    int sound);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int flag, float distance, unsigned char channel, int last);

void Lvl05CardGameController_Shock__FP4Moby(Moby *moby)
{
    MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
        moby, (const MobyShockedConfig *)D_L15_00298B60, 0.0f, 0, 0, 1, 0, 1);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L15_0039B0C0[7], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
