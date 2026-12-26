/* SNDSTREAM_SetGlobalVolume__Ff11STREAM_TYPE -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the volume of the channel group of a kind of stream. The music groups are scaled by
 * the common music volume.
 */

struct ChannelGroup;
extern float D_FE_000F4E20;
extern struct ChannelGroup *D_FE_00141C4C;
extern struct ChannelGroup *D_FE_00141C50;
extern struct ChannelGroup *D_FE_00141C54;
extern int setVolume__Q24FMOD12ChannelGroupf(struct ChannelGroup *group, float volume);

void SNDSTREAM_SetGlobalVolume__Ff11STREAM_TYPE(float volume, int type)
{
    struct ChannelGroup *group = 0;

    switch (type) {
    case 0:
    case 3:
    case 4:
        volume *= D_FE_000F4E20;
        group = D_FE_00141C4C;
        break;
    case 1:
        group = D_FE_00141C50;
        break;
    case 2:
        group = D_FE_00141C54;
        break;
    }
    setVolume__Q24FMOD12ChannelGroupf(group, volume);
}
