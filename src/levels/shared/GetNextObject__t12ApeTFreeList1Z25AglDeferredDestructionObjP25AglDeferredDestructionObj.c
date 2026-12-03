/* Follow the link in the node header preceding the current payload. */

struct FreeListObject;
struct ApeFreeList;

struct ApeFreeListNode {
    struct ApeFreeListNode *next;
};

extern unsigned int GetOffset__15ApeFreeListNode(void);

struct FreeListObject *GetNextObject__t12ApeTFreeList1Z25AglDeferredDestructionObjP25AglDeferredDestructionObj(
    const struct ApeFreeList *self, struct FreeListObject *object)
{
    struct ApeFreeListNode *current = (struct ApeFreeListNode *)((char *)object - 16);
    struct ApeFreeListNode *next = current->next;

    return next ? (struct FreeListObject *)((char *)next + GetOffset__15ApeFreeListNode()) : 0;
}
