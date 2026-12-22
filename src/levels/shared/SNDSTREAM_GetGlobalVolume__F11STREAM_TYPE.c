/* SNDSTREAM_GetGlobalVolume__F11STREAM_TYPE -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the volume of the channel group of a kind of stream, without the common music
 * volume that is part of the music groups.
 */

struct ChannelGroup;
extern float L_0F4E20;
extern struct ChannelGroup *L_141C4C;
extern struct ChannelGroup *L_141C50;
extern struct ChannelGroup *L_141C54;
extern int getVolume__Q24FMOD12ChannelGroupPf(struct ChannelGroup *group, float *volume);

float SNDSTREAM_GetGlobalVolume__F11STREAM_TYPE(int type)
{
    float volume = 1.0f;
    float scale = 1.0f;
    struct ChannelGroup *group = 0;

    switch (type) {
    case 0:
    case 3:
    case 4:
        scale = 1.0f / L_0F4E20;
        group = L_141C4C;
        break;
    case 1:
        group = L_141C50;
        break;
    case 2:
        group = L_141C54;
        break;
    }
    getVolume__Q24FMOD12ChannelGroupPf(group, &volume);
    volume *= scale;
    return volume;
}
