/* func_0014E3C0 -- 236 bytes.
 *
 * A function of the boot executable at 0x0014E3C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Limits the value to 0 to 1 and stores it at offset 0x38. Then, for every entry
 * of the group, it goes through the channels of the system that are in use and
 * gives those that belong to the entry their own value again with
 * func_00140FC0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Channel {
    Node node;
    char pad_0C[0x28];
    void *field_34;
    char pad_38[0x94];
    float field_CC;
} Channel;
typedef struct System {
    char pad_000[0x160];
    Node channels;
} System;
typedef struct Group {
    Node node;
    int unk_0C;
    System *system;
    void *field_14;
    Node sounds;
    char pad_24[0x14];
    float field_38;
} Group;
extern int func_00145068(Channel *channel, void **sound);
extern int func_00140FC0(Channel *channel, float value, int unk);

int func_0014E3C0(Group *self, float value)
{
    Node *node;
    if (value < 0.0f) value = 0.0f;
    if (value > 1.0f) value = 1.0f;
    self->field_38 = value;
    for (node = self->sounds.next; node != &self->sounds; node = node->next) {
        void *sound = node->data;
        Node *entry;
        for (entry = self->system->channels.next; entry != &self->system->channels; entry = entry->next) {
            Channel *channel = (Channel *)entry;
            if (channel->field_34) {
                void *current = 0;
                func_00145068(channel, &current);
                if (current == sound) func_00140FC0(channel, channel->field_CC, 0);
            }
        }
    }
    return 0;
}
