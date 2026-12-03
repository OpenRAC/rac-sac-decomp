/* Return the payload of the first node in the free list. */

struct FreeListObject;
struct ApeFreeListNode;

struct ApeFreeList {
    struct ApeFreeListNode *first;
};

extern unsigned int GetOffset__15ApeFreeListNode(void);

struct FreeListObject *GetFirstObject__t12ApeTFreeList1Z25AglDeferredDestructionObj(
    const struct ApeFreeList *self)
{
    struct ApeFreeListNode *node = self->first;

    if (!node)
        return 0;
    return (struct FreeListObject *)((char *)node + GetOffset__15ApeFreeListNode());
}
