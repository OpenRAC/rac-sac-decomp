extern int g_boot_001FFB570;

struct BootState
{
    char pad00[0x40];
    float f40;
    float f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    char pad58[12];
    int f64;
};

extern void func_00115858(struct BootState *self, int flag);

void func_00103598(struct BootState *self, int flag)
{
    self->f64 = (int)(long)&g_boot_001FFB570;
    if (flag & 1) {
        func_00115858(self, flag & 1);
    }
}
