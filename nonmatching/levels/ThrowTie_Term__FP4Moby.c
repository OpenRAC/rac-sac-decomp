/* LEVEL1.REL 0x10C720, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x10C744 (84 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern void PAR_DestroyGroup__FP9PAR_Group(void *);
extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    unsigned char reserved_0[0x1CC];
    int field_1cc;
    unsigned char reserved_1d0[0x10];
    unsigned char field_1e0;
};

struct Object {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0x12];
    struct Object_58 *field_58;
};

void ThrowTie_Term__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if ((unsigned int) (object->field_45 - 2) < 2U) {
        PAR_DestroyGroup__FP9PAR_Group(object_1 + 4);
        if (object_1->field_1e0 != 0) {
            PAR_DestroyGroup__FP9PAR_Group(object_1 + 0x20);
        }
    }
    MOBY_StopSound__FUi(object_1->field_1cc);
}
