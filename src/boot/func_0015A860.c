/* func_0015A860 -- 708 bytes.
 *
 * A function of the boot executable at 0x0015A860; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Plays a sound on a channel; the index -2 reuses the channel whose handle the
 * last argument points to. When the group of the sound already has as many
 * channels as it allows, its mode decides: 0 gives error 42, 1 goes on with a
 * mark set for func_0013FAF8 and 2 takes over the channel of the group with the
 * lowest value from func_00144FA8. Stores the handle of the channel, or 0 after
 * most errors. Returns 0 or an error code: 37 without a sound, 55 for a sound
 * that is not ready, 25 for one of type 15. With the index -2 the last argument
 * is read again at the end without the null test made elsewhere.
 */

typedef struct SoundGroup {
    char pad_00[0x28];
    int limit;                      /* 0x28 */
    int mode;                       /* 0x2C */
} SoundGroup;
typedef struct Sound {
    char pad_000[0x10];
    int type;                       /* 0x010 */
    char pad_014[0xF8];
    int state;                      /* 0x10C */
    SoundGroup *group;              /* 0x110 */
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;                   /* 0x14 */
} Real;
typedef struct Channel Channel;
struct Channel {
    Channel *next;                  /* 0x00 */
    char pad_04[0x1C];
    int index;                      /* 0x20 */
    char pad_24[4];
    unsigned int nextHandle;        /* 0x28 */
    char pad_2C[8];
    Real *real;                     /* 0x34 */
    char pad_38[0x3C];
    unsigned int handle;            /* 0x74 */
};
typedef struct ChannelList {
    Channel *next;
} ChannelList;
typedef struct System {
    char pad_000[0x160];
    ChannelList usedChannels;       /* 0x160 */
} System;

extern int func_00143A10(unsigned int handle, Channel **out);
extern int func_0014E628(SoundGroup *group, int *count);
extern int func_00144FA8(Channel *channel, float *value);
extern int func_00154678(System *self, int index, Sound *sound, Channel **out);
extern int func_0013FAF8(Channel *channel, Sound *sound, int paused, int a3, int a4);
extern int func_001409D0(Channel *channel, int mode);
extern int func_0013EC58(Channel *channel);
extern int func_00143B78(Channel *channel, int a1);

int func_0015A860(System *self, int index, Sound *sound, int paused, unsigned int *out)
{
    Channel *channel = 0;
    int mark = 0;
    int result;

    if (out && index == -2) func_00143A10(*out, &channel);
    if (!sound) {
        if (out) *out = 0;
        return 37;
    }
    if (sound->state) {
        if (out) *out = 0;
        return 55;
    }
    if (sound->type == 15) return 25;
    if (sound->group && sound->group->limit >= 0) {
        int count;
        result = func_0014E628(sound->group, &count);
        if (result) return result;
        if (count >= sound->group->limit) {
            switch (sound->group->mode) {
            case 0:
                return 42;
            case 1:
                mark = 1;
                break;
            case 2: {
                Channel *item;
                float lowest = 9999.0f;
                for (item = self->usedChannels.next; item != (Channel *)&self->usedChannels; item = item->next) {
                    if (item->real && item->real->sound && item->real->sound->group == sound->group) {
                        float value;
                        func_00144FA8(item, &value);
                        if (value < lowest) {
                            lowest = value;
                            channel = item;
                            index = item->index;
                        }
                    }
                }
                break;
            }
            }
        }
    }
    result = func_00154678(self, index, sound, &channel);
    if (result) {
        if (out) *out = 0;
        return result;
    }
    result = func_0013FAF8(channel, sound, paused, 1, mark);
    if (result) {
        if (out) *out = 0;
        func_001409D0(channel, 86);
        return result;
    }
    result = func_0013EC58(channel);
    if (result) {
        if (out) *out = 0;
        return result;
    }
    if (index == -2 && *out) {
        channel->handle = channel->nextHandle;
    } else {
        result = func_00143B78(channel, 1);
        if (result) {
            if (out) *out = 0;
            return result;
        }
    }
    if (out) *out = channel->handle;
    return 0;
}
