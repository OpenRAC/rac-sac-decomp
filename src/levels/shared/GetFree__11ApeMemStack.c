extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int size, unsigned int alignment);

struct ApeMemStack {
    unsigned char reserved[4];
    const unsigned char *end;
    const unsigned char *current;
};

int GetFree__11ApeMemStack(const struct ApeMemStack *stack)
{
    int remaining = stack->end - stack->current;
    return (remaining - ApeAlign__H1ZUi_X01Ui_X01(4, 0x10)) - 0x10;
}
