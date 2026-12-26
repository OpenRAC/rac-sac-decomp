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
    int f58;
    char pad5C[8];
    int f64;
};

extern void func_00102610(void *p);

void func_00103618(struct BootState *self)
{
    void *p = &g_boot_00297550;

    self->f54 = 1;
    self->f58 = 0;
    func_00102610(p);
}
