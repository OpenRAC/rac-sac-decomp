/* SOUND_SetGlobalVolume__Ff -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the volume of the master channel group.
 */

typedef struct ChannelGroup ChannelGroup;

extern ChannelGroup *D_FE_00141C48;
extern int setVolume__Q24FMOD12ChannelGroupf(ChannelGroup *group, float volume);

void SOUND_SetGlobalVolume__Ff(float volume)
{
    if (D_FE_00141C48 != 0) {
        setVolume__Q24FMOD12ChannelGroupf(D_FE_00141C48, volume);
    }
}
