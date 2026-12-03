extern void Level01MuseumHelpManager_StartStatueMoving__Fv(void);

struct Object {
    unsigned char reserved_0[0x58];
    signed char *field_58;
};

void Lvl01StatueArm_TurnOn__FP4Mobyb(struct Object *object, signed char argument_2)
{
    *object->field_58 = argument_2;
    Level01MuseumHelpManager_StartStatueMoving__Fv();
}
