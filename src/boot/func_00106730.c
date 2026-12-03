typedef struct { float x; float y; float z; float w; } Quat;

extern Quat g_boot_00286490;

void func_00106730(int *p, int n)
{
    if (n != 0xFFFF)
        return;
    if (p == 0)
        return;
    {
        float zero = 0.0f;
        g_boot_00286490.x = zero;
        g_boot_00286490.y = zero;
        g_boot_00286490.z = zero;
        g_boot_00286490.w = 1.0f;
    }
}
