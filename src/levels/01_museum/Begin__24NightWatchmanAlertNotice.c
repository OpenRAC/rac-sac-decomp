/* Begin__24NightWatchmanAlertNotice -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the notice state of the night watchman and plays its alarm sound.
 */

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

struct Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct NightWatchmanAlertNotice {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NightWatchmanAlertNotice;

extern const SoundHandle g_nwsAlarmSoundAsset;
extern void Begin__11AlertNotice(NightWatchmanAlertNotice *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(struct Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

void Begin__24NightWatchmanAlertNotice(NightWatchmanAlertNotice *self)
{
    Begin__11AlertNotice(self);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self->machine->moby, &g_nwsAlarmSoundAsset, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
