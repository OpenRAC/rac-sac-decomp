/* func_0016B068 -- 76 bytes.
 *
 * A function of the boot executable at 0x0016B068; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an output object: the common part, the thread inside it, the two
 * method tables and one field set to 0. Returns the object.
 */

typedef struct Output {
    char pad_000[0x18];
    const void *methods;        /* 0x018 */
    char pad_01C[0xDC];
    char thread[0x124];         /* 0x0F8 */
    const void *threadMethods;  /* 0x21C */
    char pad_220[0x4];
    int unk_224;                /* 0x224 */
} Output;

extern const char D_002021F0[];
extern const char D_00203770[];
extern void *func_0015CDD8(void *thread);
extern Output *func_00174C28(Output *self);

Output *func_0016B068(Output *self)
{
    func_00174C28(self);
    func_0015CDD8(self->thread);
    self->threadMethods = D_002021F0;
    self->methods = D_00203770;
    self->unk_224 = 0;
    return self;
}
