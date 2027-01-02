/* HOOKSHOT_Update__FP7RATCHET -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the hookshot: finds a target when none is held,
 * contracts the helicopter pack, re-arms the state flags and timer, then
 * runs the substate update, post and change steps.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0661A8.c.
 */

typedef struct {
    char pad_000[0x373];
    unsigned char f_373;
    char pad_374[0x770 - 0x374];
    float f_770;
    char pad_774[0xB94 - 0x774];
    void *p_B94;
    char pad_B98[0xC00 - 0xB98];
    void *p_C00;
    char pad_C04[0xC3F - 0xC04];
    unsigned char f_C3F;
} Ratchet;

extern void *HOOKSHOT_FindNearPlayer__FP7RATCHETb(Ratchet *self, int flag);
extern void Helipack_Contract__FP4Moby(void *moby);
extern void HOOKSHOT_UpdateSubstates__FP7RATCHET(Ratchet *self);
extern void HOOKSHOT_PostSubstates__FP7RATCHET(Ratchet *self);
extern void HOOKSHOT_ChangeSubstates__FP7RATCHET(Ratchet *self);

void HOOKSHOT_Update__FP7RATCHET(Ratchet *self)
{
    if (self->p_C00 == 0) {
        self->p_C00 = HOOKSHOT_FindNearPlayer__FP7RATCHETb(self, 0);
        if (self->p_C00 == 0) {
            return;
        }
    }
    if (self->p_B94 != 0) {
        Helipack_Contract__FP4Moby(self->p_B94);
    }
    self->f_C3F = 0;
    self->f_373 = 1;
    self->f_770 = 2.0f * (1.0f / 25.0f);
    HOOKSHOT_UpdateSubstates__FP7RATCHET(self);
    HOOKSHOT_PostSubstates__FP7RATCHET(self);
    HOOKSHOT_ChangeSubstates__FP7RATCHET(self);
}
