/* PLAYER_LevelUpPlayer__FP6PLAYER -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the player by one power level and plays the level-up sound when that
 * succeeds. Returns the result of the change. The result of the sound call is dropped.
 */

typedef struct Moby Moby;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
    char pad_264[0x510];
    int level; /* 0x774 */
} PLAYER;

extern SOUND_ASSET_HANDLE g_globalSoundHandle[];

extern int PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib(PLAYER *player, unsigned int level, int restore);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

int PLAYER_LevelUpPlayer__FP6PLAYER(PLAYER *self)
{
    int changed = PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib(self, self->level + 1, 0);

    if (changed) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->moby, GetSound(g_globalSoundHandle, 4), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return changed;
}
