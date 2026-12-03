struct MenuNode {
    unsigned char reserved[0xC];
    int kind;
};

int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const struct MenuNode *node)
{
    if (node != 0)
        return node->kind == 2;
    return 0;
}
