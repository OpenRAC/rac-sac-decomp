extern void CHEAT_FakeActivateWeaponSwitching__Fv(void);

struct Object {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

int Arena3_WeaponCycle__FP4Moby(struct Object *object)
{
    if ((unsigned int) (object->field_45 - 0xA) >= 2U) {
        CHEAT_FakeActivateWeaponSwitching__Fv();
    }
    return 0;
}
