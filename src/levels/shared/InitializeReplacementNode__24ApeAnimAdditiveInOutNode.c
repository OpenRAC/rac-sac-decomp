/* Install the node held by the replacement reference. */

struct AnimationNode;
struct ReplacementVtable {
    unsigned char prefix[0x28];
    short adjustment;
    void (*replace)(void *node, struct AnimationNode *replacement, int flags);
};

struct AdditiveNode {
    unsigned char prefix[0xC];
    struct AnimationNode **replacement;
    unsigned char reserved[0x14];
    const struct ReplacementVtable *vtable;
};

struct AnimationNode *InitializeReplacementNode__24ApeAnimAdditiveInOutNode(struct AdditiveNode *node)
{
    struct AnimationNode *replacement = *node->replacement;
    const struct ReplacementVtable *vtable = node->vtable;

    vtable->replace((unsigned char *)node + vtable->adjustment, replacement, 0);
    return replacement;
}
