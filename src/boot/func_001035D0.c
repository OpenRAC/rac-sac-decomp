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

void func_001035D0(struct BootState *self)
{
    self->f4C = self->f48;
    self->f40 = 1.0f;
    self->f50 = 0;
    self->f48 = 0;
    self->f44 = 0;
}
