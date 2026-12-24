/* func_0016A1F0 -- 400 bytes.
 *
 * A function of the boot executable at 0x0016A1F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for a node in a circular list and copies its contents to the record
 * given. With an index of 0 or more it takes the node at that index,
 * counting only nodes of the given name when there is one. With a negative
 * index it takes the first updated node, again of the given name when there
 * is one. The updated mark of the node is cleared if it was set. Returns 0,
 * or 75 when no node fits.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    struct Node *prev;          /* 0x04 */
    void *unk_08;               /* 0x08 */
    int type;                   /* 0x0C */
    int dataType;               /* 0x10 */
    char *name;                 /* 0x14 */
    void *data;                 /* 0x18 */
    int unk_1C;                 /* 0x1C */
    unsigned int size;          /* 0x20 */
    int isUpdated;              /* 0x24 */
    int isUnique;               /* 0x28 */
    int unk_2C;                 /* 0x2C */
} Node;

typedef struct Record {
    int type;                   /* 0x00 */
    int dataType;               /* 0x04 */
    char *name;                 /* 0x08 */
    void *data;                 /* 0x0C */
    unsigned int size;          /* 0x10 */
    int isUpdated;              /* 0x14 */
} Record;

extern int func_00153490(const char *a, const char *b);

static __inline__ Node *GetNode(Node *list, int index)
{
    Node *node = list->next;

    if (node == list) return 0;
    for (; index > 0; index--) {
        node = node->next;
        if (node == list) return 0;
    }
    return node;
}

int func_0016A1F0(Node *list, const char *name, int index, Record *record)
{
    Node *node;
    Node *current;

    if (index >= 0) {
        if (!name) {
            Node *found = GetNode(list, index);
            node = found;
            if (!node) return 75;
        } else {
            int count = 0;
            for (current = list->next; current != list; current = current->next) {
                node = current;
                if (!func_00153490(node->name, name)) {
                    if (count == index) break;
                    count++;
                }
            }
            if (current == list) return 75;
        }
    } else if (!name) {
        for (current = list->next; ; current = current->next) {
            if (current == list) return 75;
            node = current;
            if (node->isUpdated) break;
        }
    } else {
        for (current = list->next; current != list; current = current->next) {
            node = current;
            if (node->isUpdated && !func_00153490(node->name, name)) break;
        }
        if (current == list) return 75;
    }

    record->type = node->type;
    record->dataType = node->dataType;
    record->name = node->name;
    record->data = node->data;
    record->size = node->size;
    record->isUpdated = node->isUpdated;
    if (node->isUpdated) node->isUpdated = 0;
    return 0;
}
