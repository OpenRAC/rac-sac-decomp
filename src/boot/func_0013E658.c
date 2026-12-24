/* func_0013E658 -- 84 bytes.
 *
 * A function of the boot executable at 0x0013E658; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the value stored at 0x74 of a channel of a group, by the number of the
 * channel. Returns 37 without a place for the result or when there is no such
 * channel.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Channel {
    char pad_00[0x74];
    void *unk_74;
} Channel;
typedef struct Group {
    char pad_00[0x28];
    Node channels;
} Group;

int func_0013E658(Group *self, int index, void **out)
{
    Node *node;
    int i = 0;
    if (!out) return 37;
    *out = 0;
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        if (i == index) {
            *out = ((Channel *)node->data)->unk_74;
            return 0;
        }
        i++;
    }
    return 37;
}
