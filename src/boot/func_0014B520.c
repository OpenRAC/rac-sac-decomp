/* func_0014B520 -- 140 bytes.
 *
 * A function of the boot executable at 0x0014B520; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object: calls func_0013DA78 on it, sets its table at
 * offset 0x254, clears the first two words of its four slots and its other
 * fields, and sets field_234 to 1. Returns the object.
 */

typedef struct {
    int field_00;
    void *field_04;
    char settings[0x7C];    /* 0x08 */
} Slot;                     /* 0x84 */

typedef struct {
    char pad_000[0x10];
    Slot slots[4];          /* 0x010 */
    void *system;           /* 0x220 */
    int field_224;
    float field_228;
    int field_22C;
    int field_230;
    int field_234;
    int field_238;
    float field_23C;
    float field_240;
    float field_244;
    float field_248;
    float field_24C;
    float field_250;
    const void *table;      /* 0x254 */
} Object;

extern const int D_002010C0[];

extern void func_0013DA78(void *self);

Object *func_0014B520(Object *self)
{
    int i;

    func_0013DA78(self);
    self->table = D_002010C0;
    for (i = 0; i < 4; i++) {
        self->slots[i].field_00 = 0;
        self->slots[i].field_04 = 0;
    }
    self->system = 0;
    self->field_23C = 0.0f;
    self->field_240 = 0.0f;
    self->field_244 = 0.0f;
    self->field_248 = 0.0f;
    self->field_24C = 0.0f;
    self->field_250 = 0.0f;
    self->field_228 = 0.0f;
    self->field_230 = 0;
    self->field_22C = 0;
    self->field_234 = 1;
    self->field_224 = 0;
    return self;
}
