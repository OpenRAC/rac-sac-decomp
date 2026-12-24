/* func_0015AB28 -- 596 bytes.
 *
 * A function of the boot executable at 0x0015AB28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a sound held by a system. When the third method of the sound says
 * so, the list at 0xCE0 is searched under the lock at 0xE34 for entries that
 * belong to the sound: an entry for the sound itself, for its current part
 * or for one of its parts is given to func_00143F60 outside the lock, and a
 * part that is not the current one is taken out of the table of its owner.
 * Unless the last entry looked at was given away, and if the sound is in
 * use, every busy channel of the list at 0x160 that plays it is stopped.
 * Ends with func_00159B08 on the system and returns 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Codec {
    char pad_00[0xC8];
    int flags;
} Codec;
typedef struct Entry {
    int index;
    int unk_04;
} Entry;
typedef struct Sound {
    char pad_000[0x24];
    int length;
    char pad_028[0x14];
    Codec *codec;
    char pad_040[0x40];
    struct Sound **parts;
    char pad_084[4];
    int partCount;
    char pad_08C[0xC];
    Entry *entries;
    char pad_09C[0x84];
    int useCount;
    char pad_124[0xC];
    Method *methods;
    char pad_134[0x14];
    int unk_148;
} Sound;
typedef struct Stream {
    char pad_00[0xC];
    void *channel;
    char pad_10[4];
    Sound *sound;
    char pad_18[0x30];
    int entry;
} Stream;
typedef struct Channel {
    Node node;
    char pad_0C[0x28];
    void *real;
} Channel;
typedef struct System {
    char pad_000[0x160];
    Node channels;
    char pad_16C[0xB74];
    Node streams;
    char pad_CEC[0x148];
    void *lock;
} System;

extern int func_001409D0(Channel *channel, int mode);
extern int func_00143F60(void *channel);
extern int func_00145068(Channel *channel, Sound **sound);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00159B08(System *self);

static __inline__ int IsEmpty(const Node *list)
{
    return list->next == list && list->prev == list;
}

int func_0015AB28(System *self, Sound *sound)
{
    int stopped = 0;
    Node *next;

    if (sound->methods[3].call((char *)sound + sound->methods[3].delta)) {
        func_0014A258(self->lock);
        if (!IsEmpty(&self->streams)) {
            Node *node = self->streams.next;

            while (node != &self->streams) {
                Stream *stream = (Stream *)node->data;
                Sound *owner = stream->sound;

                next = node->next;
                stopped = 0;
                if (!owner) {
                    node = next;
                    continue;
                }
                if (owner == sound || (owner->entries && owner->parts[owner->entries[stream->entry].index] == sound)) {
                    func_0014A2C0(self->lock);
                    stopped = 1;
                    func_00143F60(stream->channel);
                    func_0014A258(self->lock);
                } else if (owner->entries) {
                    int i;

                    for (i = 0; i < owner->partCount; i++) {
                        if (owner->parts[i] == sound) {
                            if (!owner->codec || !(owner->codec->flags & 0x10)) owner->length -= sound->length;
                            owner->parts[i] = 0;
                            break;
                        }
                    }
                    node = next;
                    continue;
                } else if (owner->parts) {
                    int i;

                    for (i = 0; i < owner->partCount; i++) {
                        if (owner->parts[i] == sound) {
                            func_0014A2C0(self->lock);
                            stopped = 1;
                            func_00143F60(stream->channel);
                            func_0014A258(self->lock);
                            break;
                        }
                    }
                } else {
                    if (owner->unk_148 != sound->unk_148) {
                        node = next;
                        continue;
                    }
                    func_0014A2C0(self->lock);
                    stopped = 1;
                    func_00143F60(stream->channel);
                    func_0014A258(self->lock);
                }
                node = next;
            }
        }
        func_0014A2C0(self->lock);
    }
    if (!stopped && sound->useCount) {
        Node *node = self->channels.next;

        while (node != &self->channels) {
            Channel *channel = (Channel *)node;

            next = node->next;
            if (channel->real) {
                Sound *current = 0;

                func_00145068(channel, &current);
                if (current == sound) func_001409D0(channel, 0x57);
            }
            node = next;
        }
    }
    func_00159B08(self);
    return 0;
}
