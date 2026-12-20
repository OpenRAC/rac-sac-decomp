/* SetDef__16ApeLightInstanceP11ApeIDefBase -- 144 bytes. FE.REL 0x0B9860 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4A; 7 of 36 words differ.
 * Retail compares the state byte to 2 using an xor with the constant and a
 * branch-likely on the result, while the attempt loads the constant into a
 * register and compares two registers. The flag-word load, constant and or
 * also use swapped registers. Instruction selection for the compare plus
 * register allocation.
 *
 * Applies the base definition, sets the light's state byte from the
 * definition (or 3 if none), and queues the light once when the state byte
 * equals 2, marking it queued with a flag bit.
 *
 * Reopen with the state byte tested through a local copy set earlier or the
 * compare against 2 written as an inequality-first form, and consider
 * whether the flag byte and flag word are really separate fields rather
 * than a union overlay.
 */
struct ApeIDefBase;
struct ApeLightInstance;

struct LightDefData {
    char pad_00[0x70];
    int value70;                        /* 0x70 */
};

union LightFlags {
    unsigned long long bits;            /* 0x150..0x157 */
    unsigned char byte0;                /* 0x150 */
};

struct ApeLightInstance {
    char pad_00[0xCC];
    struct LightDefData *def;           /* 0xCC */
    char pad_D0[0x80];
    union LightFlags flags;             /* 0x150 */
};

extern char D_FE_00251730[];
extern void SetDef__6ApeObjP11ApeIDefBase(struct ApeLightInstance *self, struct ApeIDefBase *def);
extern void Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(void *array, struct ApeLightInstance **item);

void SetDef__16ApeLightInstanceP11ApeIDefBase(struct ApeLightInstance *self, struct ApeIDefBase *def)
{
    struct ApeLightInstance *item;
    int state;

    SetDef__6ApeObjP11ApeIDefBase(self, def);
    if (def != 0) {
        state = self->def->value70;
        self->flags.byte0 = state;
    } else {
        self->flags.byte0 = 3;
    }
    if ((self->flags.bits & 0x100) != 0) {
        return;
    }
    if (self->flags.byte0 == 2) {
        item = self;
        Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(D_FE_00251730, &item);
        self->flags.bits = self->flags.bits | 0x100;
    }
}
