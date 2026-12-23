/* Begin__12Piggy_Revert -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the sound of the pig turning back.
 */

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Revert {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Revert;

extern SOUND_ASSET_HANDLE D_L03_003DA718;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int force);

void Begin__12Piggy_Revert(Piggy_Revert *self)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->machine->moby, &D_L03_003DA718, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
