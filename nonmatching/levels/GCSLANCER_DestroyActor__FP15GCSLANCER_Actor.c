/* GCSLANCER_DestroyActor__FP15GCSLANCER_Actor -- 192 bytes. LEVEL24.REL 0x0CD220 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2E; 3 of 48 words differ.
 * Retail loads the state-table pointer before the actor's current-state
 * field; the attempt loads the current-state field first. The temporaries
 * holding the table pointer and the current index are therefore swapped, as
 * is the multiply operand. Class: register allocation and load order.
 *
 * Runs the current state's callback if set, calls the per-state callbacks
 * of the whole state table, then destroys the shield and laser child
 * effects.
 *
 * Reopen with the state table pointer loaded into a local before the
 * current-state index is read, matching the retail load order, while
 * keeping the second read of the table pointer for the loop as retail does.
 */
/* First differing body byte 0x2C: retail loads the state table pointer before the cur field, compiled loads cur first; register and load-order mismatch. */

typedef struct GCSLANCER_Actor GCSLANCER_Actor;

typedef struct {
    int pad0;
    void (*cb4)(GCSLANCER_Actor *o);
    int pad8;
    void (*cbC)(GCSLANCER_Actor *o);
    char pad10[0xC];
} GCSLANCER_State;

typedef struct {
    GCSLANCER_State *states;
    int count;
} GCSLANCER_StateSet;

struct GCSLANCER_Actor {
    int pad0;
    int cur;                    /* 0x04 */
};

extern GCSLANCER_StateSet D_L24_0025B778;
extern void GCSSHIELD_Destroy__FP16GCSSHIELD_Effect(void *p);
extern void GCSLASER_Destroy__FP17GCSLASER_Instance(void *p);

void GCSLANCER_DestroyActor__FP15GCSLANCER_Actor(GCSLANCER_Actor *self)
{
    GCSLANCER_State *s;
    GCSLANCER_State *end;
    void (*cb)(GCSLANCER_Actor *o);
    char *shield;
    char *laser;
    int idx;

    idx = self->cur;
    cb = D_L24_0025B778.states[idx].cbC;
    if (cb)
        cb(self);
    shield = (char *)self + 0x2A0;
    laser = (char *)self + 0x32C;
    s = D_L24_0025B778.states;
    end = s + D_L24_0025B778.count;
    for (; s != end; s++) {
        if (s->cb4)
            s->cb4(self);
    }
    GCSSHIELD_Destroy__FP16GCSSHIELD_Effect(shield);
    GCSLASER_Destroy__FP17GCSLASER_Instance(laser);
}
