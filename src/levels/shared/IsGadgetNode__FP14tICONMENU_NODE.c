struct IconMenuNode {
    unsigned char reserved[0xC];
    int kind;
};

int IsGadgetNode__FP14tICONMENU_NODE(const struct IconMenuNode *node)
{
    if (node != 0) {
        int kind = node->kind;
        int gadget = 0;

        if (kind == 0 || kind == 4)
            gadget = 1;
        return gadget;
    }
    return 0;
}
