extern char g_boot_00297550;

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

extern void func_001029C8(void *p);

void func_00103680(struct BootState *self)
{
    self->f54 = 0;
    func_001029C8(&g_boot_00297550);
}
