/* GetData__11ApeFreeListP15ApeFreeListNode -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the payload of a free list node, or null for a null node.
 */

struct ApeFreeListNode;

/* A static method: the header size is the same for every node. */
extern unsigned int GetOffset__15ApeFreeListNode(void);

void *GetData__11ApeFreeListP15ApeFreeListNode(struct ApeFreeListNode *node)
{
    void *data;

    if (!node) {
        data = 0;
    } else {
        data = (char *)node + GetOffset__15ApeFreeListNode();
    }
    return data;
}
