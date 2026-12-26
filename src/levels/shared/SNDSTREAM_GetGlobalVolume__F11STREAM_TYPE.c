/* SNDSTREAM_GetGlobalVolume__F11STREAM_TYPE -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the volume of the channel group of a kind of stream, without the common music
 * volume that is part of the music groups.
 */

struct ChannelGroup;
extern float D_FE_000F4E20;
extern struct ChannelGroup *D_FE_00141C4C;
extern struct ChannelGroup *D_FE_00141C50;
extern struct ChannelGroup *D_FE_00141C54;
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
        scale = 1.0f / D_FE_000F4E20;
        group = D_FE_00141C4C;
        break;
    case 1:
        group = D_FE_00141C50;
        break;
    case 2:
        group = D_FE_00141C54;
        break;
    }
    getVolume__Q24FMOD12ChannelGroupPf(group, &volume);
    volume *= scale;
    return volume;
}
