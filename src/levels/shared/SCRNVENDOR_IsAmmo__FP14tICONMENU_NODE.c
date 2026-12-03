struct MenuNode {
    unsigned char reserved[0xC];
    int kind;
};

int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const struct MenuNode *node)
{
    if (node != 0)
        return node->kind == 1;
    return 0;
}
