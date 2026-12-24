/* func_0013D460 -- 260 bytes.
 *
 * A function of the boot executable at 0x0013D460; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the unit at 0x1C of a group that has no unit of its own at 0x18 and
 * does the same for all subgroups. Then, for each channel of the group, the
 * unit that func_001451D8 delivers is passed with the former unit at 0x1C to
 * func_001489F0, which only returns the constant 50 in this program, and the
 * channel is passed to func_001420F0. Stops at the first error of these calls
 * and returns it.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0xC];
    void *head;
    void *unk_1C;
    struct Group *parent;
    struct Group *groups;
    Node channels;
} Group;
extern int func_001420F0(void *channel, Group *group, int arg3, int arg4);
extern int func_001451D8(void *channel, void **unit);
extern int func_001489F0(void *unit, void *input, int unk);

int func_0013D460(Group *self, void *unit)
{
    Node *node;
    int result;
    void *previous = self->unk_1C;
    if (self->head) return 0;
    self->unk_1C = unit;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            result = func_0013D460((Group *)node, unit);
            if (result != 0) return result;
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        void *channel = node->data;
        void *input;
        if (func_001451D8(channel, &input) == 0) {
            result = func_001489F0(previous, input, 0);
            if (result != 0) return result;
            result = func_001420F0(channel, self, 1, 1);
            if (result != 0) return result;
        }
    }
    return 0;
}
