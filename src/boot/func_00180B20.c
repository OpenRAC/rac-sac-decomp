extern int D_001CD8E0;
extern unsigned int sceMcOpen(unsigned int first, unsigned int second, int third, unsigned int flags);

unsigned int func_00180B20(unsigned int first, unsigned int second, int third)
{
    unsigned int status = sceMcOpen(first, second, third, 0x40);

    if (status == 0)
        D_001CD8E0 = 0xB;
    return status;
}
