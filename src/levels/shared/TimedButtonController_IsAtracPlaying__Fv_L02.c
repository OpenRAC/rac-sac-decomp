/* TimedButtonController_IsAtracPlaying__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the song of the rhythm game is playing.
 */

typedef struct SoundStreamInstance {
    void *unk_00;                           /* 0x00 */
    void *channel;                          /* 0x04 */
    float time;                             /* 0x08 */
} SoundStreamInstance;

extern SoundStreamInstance *D_L02_0021239C;
extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *stream);

int TimedButtonController_IsAtracPlaying__Fv(void)
{
    if (D_L02_0021239C != 0) {
        return SNDSTREAM_IsPlaying__FP19SoundStreamInstance(D_L02_0021239C);
    }
    return 0;
}
