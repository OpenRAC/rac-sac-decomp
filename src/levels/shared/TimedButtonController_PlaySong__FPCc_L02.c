/* TimedButtonController_PlaySong__FPCc -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a song of the rhythm game by name and tells whether it could be played.
 */

typedef struct SoundStreamInstance {
    void *unk_00;                           /* 0x00 */
    void *channel;                          /* 0x04 */
    float time;                             /* 0x08 */
} SoundStreamInstance;

extern SoundStreamInstance *D_L02_0021239C;
extern int *D_L02_002123A0;
extern void LevelMusic_UpdateVOStream__Fv(void);
extern SoundStreamInstance *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *handle, float volume, int type);

int TimedButtonController_PlaySong__FPCc(const char *name)
{
    LevelMusic_UpdateVOStream__Fv();
    D_L02_0021239C = SNDSTREAM_Play__FPCcPif11STREAM_TYPE(name, D_L02_002123A0, 1.0f, 0);
    return D_L02_0021239C != 0;
}
