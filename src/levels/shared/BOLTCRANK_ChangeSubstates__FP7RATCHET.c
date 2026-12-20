/* BOLTCRANK_ChangeSubstates__FP7RATCHET -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the pending substate differs from the current one, starts the blend
 * animation for substate 2 or 4, then latches the substate.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04E7E8.c.
 */

typedef struct Ratchet {
    char pad_000[0x260];
    void *moby;                 /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xABA - 0x3C0];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0xB54 - 0xABC];
    unsigned int pendingState;  /* 0xB54 */
    char pad_B58[0xB68 - 0xB58];
    int flag;                   /* 0xB68 */
} Ratchet;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend, int a, int b, float c);

void BOLTCRANK_ChangeSubstates__FP7RATCHET(Ratchet *self)
{
    unsigned int state = self->pendingState;

    if (self->substate != state) {
        switch (state) {
        case 2:
            self->anim = 0x17;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x17, 0.20000000298023224f, 0, 1, 0.0f);
            self->flag = 0;
            break;
        case 3:
            break;
        case 4:
            self->anim = 0x16;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x16, 0.20000000298023224f, 0, 1, 0.0f);
            break;
        }
        self->substate = self->pendingState;
    }
}
