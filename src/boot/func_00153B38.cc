/* func_00153B38 -- 2236 bytes.
 *
 * Shares the real voices among the channels of a sound system. The channels in
 * use are updated first, and stopped when they no longer play. Then, for each
 * virtual channel in the sorted list, it asks the output for free voices, takes
 * the missing ones from the last channels of the same kind (hardware 2D,
 * hardware 3D or software), starts the channel on the voices found, and restarts
 * the channels that lost theirs as virtual ones. A channel that finds too few
 * voices keeps its place without one. The retail code also tests again whether
 * voices are missing where this is already known, and clears the place of the last
 * channel it looked at, which is not read again.
 */

#define VOICE_LIMIT 16
#define SORTED_END (&self->sortedChannels)

/* Tells which list of voices a mode needs. */
#define GET_KIND(kind, mode) \
    if (self->output->unk_28 == self->output->unk_38) { \
        if ((mode) & 0x40) kind = 2; \
        else kind = 0; \
    } else if (!((mode) & 0x40)) { \
        kind = !((mode) & 0x10); \
    } else { \
        kind = 2; \
    }

typedef struct Method {
    short delta;
    short index;
    int (*call)(...);
} Method;

typedef struct Node {
    struct Node *next;          /* 0x0 */
    struct Node *previous;      /* 0x4 */
    void *data;                 /* 0x8 */
    unsigned int priority;      /* 0xC */
} Node;

typedef struct Real Real;

typedef struct Sound {
    char pad_000[0x14];
    void *codec;                /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char pad_01C[0x24];
    int channelCount;           /* 0x040 */
    char pad_044[0x5C];
    struct Sound *sample;       /* 0x0A0 */
    int voiceCount;             /* 0x0A4 */
    char pad_0A8[0x88];
    const Method *methods;      /* 0x130 */
    char pad_134[0x10];
    Real *stream;               /* 0x144 */
    struct Sound *subSound;     /* 0x148 */
} Sound;

struct Real {
    int unk_00;
    int index;                  /* 0x04 */
    char pad_08[0xC];
    Sound *sound;               /* 0x14 */
    void *unit;                 /* 0x18 */
    int mode;                   /* 0x1C */
    unsigned int flags;         /* 0x20 */
    char pad_24[0x60];
    int count;                  /* 0x84 */
    Real *items[VOICE_LIMIT];   /* 0x88 */
};

typedef struct Output {
    char pad_00[0x18];
    const Method *methods;      /* 0x18 */
    char pad_1C[0xC];
    void *unk_28;
    char pad_2C[0xC];
    void *unk_38;
} Output;

typedef struct System {
    char pad_000[0x160];
    Node usedChannels;          /* 0x160 */
    char pad_170[0x370];
    Node sortedChannels;        /* 0x4E0 */
    Output *output;             /* 0x4F0 */
    char pad_4F4[0x1C];
    Output *secondOutput;       /* 0x510 */
} System;

typedef struct Channel {
    Node node;                  /* 0x00 */
    char pad_10[0x20];
    int realCount;              /* 0x30 */
    Real *reals[VOICE_LIMIT];   /* 0x34 */
    unsigned int handle;        /* 0x74 */
    unsigned int flags;         /* 0x78 */
    char pad_7C[0x14];
    void *group;                /* 0x90 */
} Channel;

typedef struct Settings {
    char pad_00[0x14];
    Sound *sound;               /* 0x14 */
    void *unit;                 /* 0x18 */
    char pad_1C[8];
    int paused;                 /* 0x24 */
    char pad_28[0x10];
} Settings;                     /* 0x38 */

extern "C" {
extern int func_0013EFD8(Channel *self, Settings *settings);
extern int func_0013FAF8(Channel *self, Sound *sound, int paused, int reset, int silent);
extern int func_0013FD68(Channel *self, void *unit, int paused, int reset, int silent);
extern int func_00140810(Channel *self, int delta, int update);
extern int func_001409D0(Channel *self, int mode);
extern int func_00140E58(Channel *self, int paused);
extern int func_00142520(Channel *self, int *playing);
extern int func_00143BD8(Channel *self, Settings *settings);
extern int func_00143CF8(Channel *self, Real **items, int *count);
extern int func_00144E08(Channel *self, void *group);
extern int func_00144E48(Channel *self, int *isVirtual);
extern int func_001452C0(Channel *self, int *mode);
extern int func_00160F08(void *self, int *count);
extern void *func_001848AC(void *to, int value, unsigned int size);
int func_00153B38(System *self, int delta);
}

int func_00153B38(System *self, int delta)
{
    Node *position[3];
    Real *reals[VOICE_LIMIT];
    Channel *channels[VOICE_LIMIT];
    Real *found[VOICE_LIMIT];
    Channel *used;
    Node *node;
    int count;
    int i;

    used = (Channel *)self->usedChannels.next;
    while (used != (Channel *)&self->usedChannels) {
        Channel *next = (Channel *)used->node.next;
        int playing = 0;

        func_00142520(used, &playing);
        if (playing) func_00140810(used, delta, 0);
        func_00142520(used, &playing);
        if (!playing) func_001409D0(used, 0x7F);
        used = next;
    }

    if (!self->secondOutput) return 0;
    func_00160F08(self->secondOutput->unk_28, &count);
    if (!count) return 0;

    node = self->sortedChannels.next;
    for (i = 0; i < 3; i++) position[i] = SORTED_END;

    for (;;) {
        Channel *channel;
        int isVirtual;
        int result = 0;
        int foundCount;
        int channelCount;
        int needed;
        int mode;

        func_001848AC(reals, 0, sizeof(reals));
        func_001848AC(channels, 0, sizeof(channels));
        func_001848AC(found, 0, sizeof(found));
        isVirtual = 0;

        /* The next virtual channel that wants a voice. */
        do {
            channel = (Channel *)node->data;
            if (!channel) break;
            result = func_00144E48(channel, &isVirtual);
            if (isVirtual && !(channel->flags & 0x40)) break;
            node = node->next;
        } while (node != SORTED_END);
        if (node == SORTED_END || node == position[0] || node == position[1] || node == position[2]) break;
        if (result) break;

        channelCount = 0;
        foundCount = 0;
        if (func_00143CF8(channel, reals, 0)) return 0;
        mode = reals[0]->mode;
        if (reals[0]->sound) {
            if (reals[0]->sound->methods[3].call((char *)reals[0]->sound + reals[0]->sound->methods[3].delta)) {
                needed = reals[0]->sound->subSound->voiceCount;
            } else {
                needed = reals[0]->sound->voiceCount;
            }
        } else {
            needed = 1;
            if (!reals[0]->unit) {
fail:
                return 33;
            }
        }
        if (needed <= 0) needed = 1;

        if (foundCount < needed) {
            Real *items[VOICE_LIMIT];
            int itemCount = 0;

            func_001848AC(items, 0, sizeof(items));
            if (mode & 0x20) {
                Output *output;

                if (!reals[0]->sound) goto fail;
                output = self->output;
                output->methods[2].call((char *)output + output->methods[2].delta, mode, items, needed,
                    reals[0]->sound->channelCount, &itemCount, 1);
            }
            for (i = 0; i < itemCount; i++) found[foundCount++] = items[i];
        }

again:
        if (foundCount < needed) {
            int kind;

            GET_KIND(kind, mode)
            if (position[kind] == SORTED_END) position[kind] = position[kind]->previous;

            /* The last real channel of this kind that can give its voices. */
            for (;;) {
                if (position[kind] == node) {
                    result = 10;
                    break;
                }
                channels[channelCount] = (Channel *)position[kind]->data;
                if (position[kind] == SORTED_END) {
                    result = 10;
                    break;
                }
                func_00144E48(channels[channelCount], &isVirtual);
                if (isVirtual) {
                    channels[channelCount]->flags &= ~4;
                } else {
                    int otherMode;
                    int otherKind;

                    func_001452C0(channels[channelCount], &otherMode);
                    GET_KIND(otherKind, otherMode)
                    if (kind == otherKind) {
                        if (kind == 2 && (mode & 0x200)) {
                            Sound *sound = reals[0]->sound;

                            if (otherMode & 0x200) {
                                Real *items[VOICE_LIMIT];

                                func_001848AC(items, 0, sizeof(items));
                                func_00143CF8(channels[channelCount], items, 0);
                                if (items[0]->sound->codec == sound->codec) {
                                    result = 0;
                                    break;
                                }
                            }
                        } else {
                            result = 0;
                            break;
                        }
                    }
                }
                position[kind] = position[kind]->previous;
            }

            if (!result) {
                Real *items[VOICE_LIMIT];
                int itemCount = 0;

                func_001848AC(items, 0, sizeof(items));
                func_00143CF8(channels[channelCount], items, &itemCount);
                for (i = 0; i < itemCount; i++) found[foundCount++] = items[i];
                channelCount++;
                if (foundCount < needed) {
                    position[kind] = position[kind]->previous;
                    goto again;
                }
            } else {
                channels[channelCount] = 0;
            }
        }

        if (foundCount >= needed) {
            Settings settings[VOICE_LIMIT];
            int realMode;

            func_001452C0(channel, &realMode);
            if (channelCount) {
                for (i = 0; i < channelCount; i++) {
                    func_00143BD8(channels[i], &settings[i]);
                    func_001409D0(channels[i], 0);
                }
                for (i = needed; i < foundCount; i++) {
                    found[i]->flags &= 0xFFFFFE8F;
                    found[i]->flags |= 0x80;
                }
            } else {
                Settings saved;

                func_00143BD8(channel, &saved);
                func_001409D0(channel, 0);
                if (saved.sound && (saved.sound->mode & 0x80)) {
                    Real *stream = saved.sound->stream;

                    channel->reals[0] = stream;
                    stream->count = needed;
                    for (i = 0; i < needed; i++) {
                        stream->items[i] = found[i];
                        stream->items[i]->index = i;
                    }
                } else {
                    channel->realCount = needed;
                    channel->flags &= ~4;
                    for (i = 0; i < needed; i++) {
                        channel->reals[i] = found[i];
                        channel->reals[i]->index = i;
                    }
                }
                if (saved.unit) {
                    func_0013FD68(channel, saved.unit, 1, 0, 0);
                } else {
                    func_0013FAF8(channel, saved.sound, 1, 0, 0);
                }
                func_0013EFD8(channel, &saved);
                func_00144E08(channel, channel->group);
                func_00140E58(channel, saved.paused);
            }

            for (i = 0; i < channelCount; i++) {
                Output *output = self->secondOutput;

                output->methods[2].call((char *)output + output->methods[2].delta, realMode, reals, 1, 1, 0, 0);
                channels[i]->realCount = 1;
                channels[i]->reals[0] = reals[0];
                if (settings[i].sound) {
                    func_0013FAF8(channels[i], settings[i].sound->sample, 1, 0, 0);
                    func_0013EFD8(channels[i], &settings[i]);
                    func_00144E08(channels[i], channels[i]->group);
                    func_00140E58(channels[i], settings[i].paused);
                } else if (settings[i].unit) {
                    func_0013FD68(channels[i], settings[i].unit, 1, 0, 0);
                    func_0013EFD8(channels[i], &settings[i]);
                    func_00144E08(channels[i], channels[i]->group);
                    func_00140E58(channels[i], settings[i].paused);
                }
                node = node->next;
            }
        } else {
            channel->flags &= ~4;
        }
    }
    return 0;
}
