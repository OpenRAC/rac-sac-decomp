extern int D_001CD8E0;
extern unsigned int func_001809F8(unsigned int first, unsigned int second, int third, unsigned int flags);

unsigned int func_00180B20(unsigned int first, unsigned int second, int third)
{
    unsigned int status = func_001809F8(first, second, third, 0x40);

    if (status == 0)
        D_001CD8E0 = 0xB;
    return status;
}
