/* Move the stack base down to the aligned requested address. */

struct ApeMemStack {
    unsigned char prefix[8];
    void *base;
};

extern void *ApeAlign__H1ZPv_X01Ui_X01(void *address, unsigned int alignment);

void SetBase__11ApeMemStackPv(struct ApeMemStack *stack, void *address)
{
    if ((unsigned int)address < (unsigned int)stack->base)
        stack->base = ApeAlign__H1ZPv_X01Ui_X01(address, 16);
}
