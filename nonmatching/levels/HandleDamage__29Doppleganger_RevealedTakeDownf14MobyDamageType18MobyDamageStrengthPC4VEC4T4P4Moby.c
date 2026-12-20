/* HandleDamage__29Doppleganger_RevealedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 88 bytes. LEVEL19.REL 0x0D8CB8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1A; 3 of 22 words differ.
 * The compiled code uses a branch-likely instruction for the early return
 * with the -1 load in its slot, while retail uses an ordinary branch with
 * the -1 load in the delay slot. The registers for the intermediate data
 * pointer and the state byte are also swapped. Mismatch class is branch
 * layout combined with register allocation.
 *
 * Damage handler for the doppleganger in its revealed state. If its state
 * byte is zero it returns -1; otherwise it calls the base take-down damage
 * handler, runs the skill point check with the result, and returns the base
 * result.
 *
 * Reopen with a single-exit form where the result variable is preset to -1
 * and the call and skill check sit inside the conditional, which should
 * make the compiler load the constant unconditionally and use an ordinary
 * branch; the intermediate pointer variables could also be dropped in
 * favour of one chained access.
 */
struct Moby;

struct DopHolder {
    unsigned char pad_00[0x10];
    struct Doppleganger *dop;                             /* 0x10 */
};

struct DopMobyWrap {
    unsigned char pad_00[0x04];
    struct DopHolder *holder;                             /* 0x04 */
};

struct DopData {
    unsigned char pad_00[0x3D];
    unsigned char state;                                  /* 0x3D */
};

struct Doppleganger {
    unsigned char pad_00[0x58];
    struct DopData *data;                                 /* 0x58 */
};

extern int HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(void);
extern void Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(struct Doppleganger *dop, int result);

int HandleDamage__29Doppleganger_RevealedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(struct Moby *self)
{
    struct DopMobyWrap *wrap = (struct DopMobyWrap *)self;
    struct Doppleganger *dop = wrap->holder->dop;
    int result;

    if (dop->data->state == 0) {
        return -1;
    }
    result = HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby();
    Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(dop, result);
    return result;
}
