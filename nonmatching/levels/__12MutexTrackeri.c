/* FE.REL 0x0684F0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0684F8 (44 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned char reserved0[0x4];
    unsigned char field4;
};

extern void InitMutex__12MutexTrackeri(void);

struct Object *__12MutexTrackeri(struct Object *self, int value1)
{
    self->field4 = 0;
    InitMutex__12MutexTrackeri();
    return self;
}
