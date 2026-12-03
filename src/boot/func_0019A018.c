struct Block {
    unsigned char bytes[16];
};

extern struct Block D_00205AF8;
extern unsigned int func_00199EF0(struct Block *first, struct Block *second, int *output, unsigned int mode);

unsigned int func_0019A018(struct Block *block, int *output)
{
    return func_00199EF0(block, &D_00205AF8, output, 1);
}
