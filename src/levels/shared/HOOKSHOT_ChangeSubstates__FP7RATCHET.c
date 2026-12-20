/* HOOKSHOT_ChangeSubstates__FP7RATCHET -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hookshot blend animation for substates 2, 3 or 4 and then
 * latches the compact substate.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_066230.c.
 */

typedef struct Ratchet {
    char pad_000[0x260];
    void *moby;                 /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xABA - 0x3C0];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0xBEC - 0xABC];
    unsigned int pendingState;  /* 0xBEC */
    char pad_BF0[0xC3C - 0xBF0];
    char flag;                  /* 0xC3C */
} Ratchet;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend, int a, int b, float c);

void HOOKSHOT_ChangeSubstates__FP7RATCHET(Ratchet *self)
{
    unsigned int state = self->pendingState;

    if (state == 0)
        return;
    switch (state) {
    case 2:
        self->anim = 0x3B;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x3B, 0.10000000149011612f, 0, 1, 0.0f);
        break;
    case 3:
        self->anim = 0x3B;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x3B, 0.10000000149011612f, 0, 1, 0.0f);
        break;
    case 4:
        self->anim = 0x3B;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x3B, 0.10000000149011612f, 0, 1, 0.0f);
        break;
    }
    self->substate = self->pendingState;
    self->pendingState = 0;
    self->flag = 0;
}
