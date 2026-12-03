/* LEVEL14.REL 0x0BA5B8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0BA5E0 (68 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern unsigned char D_L14_2AFC08[];
extern int D_L14_294A00;
extern unsigned char D_L14_2D3ED8[];
extern void RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(void *, int, void *);

struct Object_58 {
    unsigned char reserved_0[0x4];
    unsigned char *field_4;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

int Arena3Dodgeball_Init__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if (object_1 != 0) {
        object_1->field_4 = D_L14_2AFC08;
    }
    RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(object_1 + 0x14, D_L14_294A00, D_L14_2D3ED8);
    return 1;
}
