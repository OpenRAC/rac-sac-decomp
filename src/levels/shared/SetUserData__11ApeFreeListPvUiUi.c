/* Forward both values to the header preceding the payload. */

struct ApeFreeListNode;

extern void SetUserData__15ApeFreeListNodeUiUi(struct ApeFreeListNode *node,
                                             unsigned int first, unsigned int second);

void SetUserData__11ApeFreeListPvUiUi(void *payload, unsigned int first, unsigned int second)
{
    struct ApeFreeListNode *node = (struct ApeFreeListNode *)((unsigned char *)payload - 16);

    SetUserData__15ApeFreeListNodeUiUi(node, second, first);
}
