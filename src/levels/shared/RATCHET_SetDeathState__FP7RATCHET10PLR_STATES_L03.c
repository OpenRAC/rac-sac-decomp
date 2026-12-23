/* RATCHET_SetDeathState__FP7RATCHET10PLR_STATES -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests a death state from 0x22 to 0x2C unless one is already active,
 * flags the object of the player and changes the state.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_03C520.c.
 */

typedef struct {
    char pad_00[0x64];
    unsigned int w_64;
} Sub;

typedef struct {
    char pad_00[0x260];
    Sub *p_260;
    char pad_264[0x850];
    unsigned short h_AB4;
    unsigned short h_AB6;
} Rec;

extern void VID_Terminate__Fv(void);
extern void RATCHET_ChangeStates__FP7RATCHET(Rec *r);

static __inline__ int OutOfRange(int v, int lo, int hi)
{
    return v > hi || v < lo;
}

void RATCHET_SetDeathState__FP7RATCHET10PLR_STATES(Rec *r, int code)
{
    Sub *sub;
    unsigned char out;

    VID_Terminate__Fv();
    out = OutOfRange(code, 0x22, 0x2C);
    if (out) {
        return;
    }
    if ((unsigned int)(r->h_AB4 - 0x23) < 9) {
        return;
    }
    sub = r->p_260;
    if (sub != 0) {
        sub->w_64 |= 8;
    }
    r->h_AB6 = code;
    RATCHET_ChangeStates__FP7RATCHET(r);
}
