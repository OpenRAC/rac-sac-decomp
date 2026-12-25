/* func_00104730 -- 156 bytes.
 *
 * A function of the boot executable at 0x00104730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resets a transition object: clears bit 38 of the global flags, three global
 * words and four words of the object, notes whether the level is neither -1 nor
 * 0, and sets the factor at 0x68 to one over D_001AED84 when that is positive.
 */

typedef struct {
    int unk_00;
    int level;                  /* 0x04 */
    char pad_08[0x30];
    unsigned long long flags;   /* 0x38 */
} Globals;

typedef struct {
    char pad_00[0x68];
    float factor;               /* 0x68 */
    int unk_6C;
    int unk_70;
    int unk_74;
    int unk_78;
    int has_level;              /* 0x7C */
} Transition;

extern int D_001AED78;
extern int D_001AED7C;
extern struct {
    int value;
} D_001AED84;
extern int D_001AED8C;
extern Globals D_00206320;

void func_00104730(Transition *self)
{
    D_001AED78 = 0;
    D_001AED7C = 0;
    D_001AED8C = 0;
    D_00206320.flags &= ~(1LL << 38);
    self->unk_74 = 0;
    self->unk_78 = 0;
    self->unk_6C = 0;
    self->unk_70 = 0;
    self->has_level = D_00206320.level != -1 && D_00206320.level != 0;
    if (D_001AED84.value > 0)
        self->factor = 1.0f / D_001AED84.value;
}
