struct Object {
    unsigned char reserved_0[0x34];
    float *field_34;
    float field_38;
};

void GCSPICKUPMODEL_RefreshTroupe__FP21GCSPICKUPMODEL_TroupePC21GCSPICKUPMODEL_Config(struct Object *object, float *argument_2)
{
    object->field_34 = argument_2;
    object->field_38 = (float) (1.0f / *argument_2);
}
