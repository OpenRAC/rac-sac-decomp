/* SpecialBreakable_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the shrapnel group for a breakable type when its form is
 * present and has a nonzero flag word.
 */

struct MobyForm {
    unsigned char pad_00[0x4];
    int flags;                          /* 0x04 */
};

struct MobyType {
    unsigned char pad_00[0x4];
    struct MobyForm *form;              /* 0x04 */
};

extern char D_L30_003A0218[];
extern char D_L30_0025E218[];
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const struct MobyForm *form, const void *config);

void SpecialBreakable_TypeInit__FP8MobyType(struct MobyType *type)
{
    struct MobyForm *form = type->form;

    if (form != 0) {
        if (form->flags != 0) {
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L30_003A0218, form, D_L30_0025E218);
        }
    }
}
