/* Begin__23MaceGladiator_SuperSlam -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the giant gladiator's super slam: forgets the previous shock wave and
 * plays the wind-up sound.
 */

typedef struct ArenaMaceGladiatorContent {
    char pad_00[0x2C];
    int shockWave;                  /* 0x2C */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    char pad_00[0x58];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct SuperSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
} SuperSlam;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L03_003D6CE8;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow,
    float range, unsigned char priority, int loop);
extern void Begin__16ArenaWindUpMelee(SuperSlam *self);

void Begin__23MaceGladiator_SuperSlam(SuperSlam *self)
{
    Moby *moby = self->machine->moby;

    moby->state->shockWave = 0;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D6CE8, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    Begin__16ArenaWindUpMelee(self);
}
