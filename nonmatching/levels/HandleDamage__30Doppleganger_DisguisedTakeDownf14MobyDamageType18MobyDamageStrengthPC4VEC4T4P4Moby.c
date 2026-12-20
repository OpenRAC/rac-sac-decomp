/* HandleDamage__30Doppleganger_DisguisedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 88 bytes. LEVEL19.REL 0x0D8C60 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1A; 3 of 22 words differ.
 * The compiled code emits a branch-likely instruction for the early return
 * with -1 in its slot, where retail uses an ordinary branch-if-nonzero with
 * the -1 load in the delay slot. The intermediate pointer and state byte
 * are also in swapped temporaries. Mismatch class is branch layout combined
 * with register allocation.
 *
 * Damage handler for the doppleganger in its disguised state. If its state
 * byte is nonzero it returns -1; otherwise it calls the base take-down
 * damage handler, runs the skill point check, and returns the base result.
 *
 * Reopen with the result preset to -1 and a single return after a
 * conditional block holding the call and skill check, mirroring the
 * revealed-state handler; both handlers share the same shape, so a form
 * that matches one should settle the other.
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

int HandleDamage__30Doppleganger_DisguisedTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(struct Moby *self)
{
    struct DopMobyWrap *wrap = (struct DopMobyWrap *)self;
    struct Doppleganger *dop = wrap->holder->dop;
    int result;

    if (dop->data->state != 0) {
        return -1;
    }
    result = HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby();
    Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(dop, result);
    return result;
}
