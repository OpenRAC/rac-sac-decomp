/* Read user data stored in the header preceding the supplied payload. */

struct ApeFreeListNode;

extern unsigned int GetUserData__C15ApeFreeListNodeUi(
    const struct ApeFreeListNode *node, unsigned int index);

unsigned int GetUserData__11ApeFreeListPvUi(const void *payload, unsigned int index)
{
    const struct ApeFreeListNode *node =
        (const struct ApeFreeListNode *)((const unsigned char *)payload - 16);

    return GetUserData__C15ApeFreeListNodeUi(node, index);
}
