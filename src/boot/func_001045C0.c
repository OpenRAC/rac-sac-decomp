/* B008 - SCUS_976.23 0x001045C0 - variante A : appel avec l'argument. */
typedef struct BootObj {
    char pad_00[0x64];
    int  field_64;
} BootObj;

extern void func_00103598(BootObj *self, int flag);
extern int g_boot_001FB748;

void func_001045C0(BootObj *self, int flag)
{
    self->field_64 = (int)&g_boot_001FB748;
    func_00103598(self, flag);
}
