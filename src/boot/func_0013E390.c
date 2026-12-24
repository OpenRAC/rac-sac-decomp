/* func_0013E390 -- 292 bytes.
 *
 * A function of the boot executable at 0x0013E390; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes eight levels to func_001414B0 for every channel of a group and of all its
 * subgroups.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0x18];
    struct Group *groups;
    Node channels;
} Group;
extern int func_001414B0(void *channel, float a, float b, float c, float d, float e, float f, float g, float h, int unk);

int func_0013E390(Group *self, float a, float b, float c, float d, float e, float f, float g, float h)
{
    Node *node;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013E390((Group *)node, a, b, c, d, e, f, g, h);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        func_001414B0(node->data, a, b, c, d, e, f, g, h, 1);
    }
    return 0;
}
