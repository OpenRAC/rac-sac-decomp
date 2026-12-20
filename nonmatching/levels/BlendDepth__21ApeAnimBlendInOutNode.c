/* BlendDepth__21ApeAnimBlendInOutNode -- 148 bytes. FE.REL 0x096F20 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * This attempt links byte-for-byte with retail in every placement, but only
 * through a construct the project rules forbid: a redundant local, head,
 * that is just a second name for the address of the head node and is used
 * as the this pointer for the second virtual call. It is not authentic
 * because it duplicates an expression the original would have written once,
 * and exists only to steer register allocation and common-subexpression
 * handling. The clean form, reading self->head_04 and passing its address
 * as this, stops matching entirely.
 *
 * Walks the linked list of nodes hanging off a blend in/out node and counts
 * how many entries give the same answer to a virtual query as the head node
 * does, calling each through an adjusted this pointer.
 *
 * Reopen with a source form where the head-node query is naturally a
 * distinct expression, for example hoisting the head's vtable and
 * adjustment into the loop-invariant position through a differently typed
 * head pointer, or knowing the real class layout so the head is a
 * base-class view rather than an alias.
 */
typedef struct ApeAnimBlendInOutNode ApeAnimBlendInOutNode;
typedef struct BlendNodeVT BlendNodeVT;
typedef struct BlendNode BlendNode;

struct BlendNodeVT {
    char pad_00[0x18];
    short adj_18;                /* this-pointer adjustment */
    char pad_1A[2];
    int (*query_1C)(void *self);
};

struct BlendNode {
    char pad_00[4];
    BlendNode *next_04;
    char pad_08[0x1C];
    BlendNodeVT *vt_24;
};

struct ApeAnimBlendInOutNode {
    char pad_00[4];
    BlendNode head_04;           /* 0x04 */
};

int BlendDepth__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    int count = 0;
    BlendNode *node = &self->head_04;

    if (node != 0) {
        BlendNode *head = node;

        do {
            int a = node->vt_24->query_1C((char *)node + node->vt_24->adj_18);
            int b = self->head_04.vt_24->query_1C((char *)head + self->head_04.vt_24->adj_18);

            if (a == b) {
                count++;
            }
            node = node->next_04;
        } while (node != 0);
    }
    return count;
}
