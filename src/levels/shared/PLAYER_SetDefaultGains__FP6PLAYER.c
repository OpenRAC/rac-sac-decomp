/* PLAYER_SetDefaultGains__FP6PLAYER -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets four default float triples in the player's gain block. The first
 * triple uses a larger value when the passive camera is active or a flag
 * word bit is set.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03C378.c.
 */
struct PLAYER {
    char pad_000[0x264];
    unsigned int flags_264;
};

typedef struct { char pad0[0x30]; float a, b, c; } U;
typedef struct { char pad0[0xC]; float a, b, c; } T;

extern int CAMDRIVER_IsPassiveCamActive__Fv(void);

static __inline__ void initU(U *t, float a, float b, float c)
{
    t->a = a;
    t->b = b;
    t->c = c;
}

static __inline__ void initT(T *t, float a, float b, float c)
{
    t->a = a;
    t->b = b;
    t->c = c;
}

void PLAYER_SetDefaultGains__FP6PLAYER(struct PLAYER *self)
{
    char *p = (char *)self;

    if (CAMDRIVER_IsPassiveCamActive__Fv() != 0 || ((self->flags_264 >> 20) & 1))
        initU((U *)(p + 0xF8), 0.15000000596046448f, 0.20000000298023224f, 10000.0f);
    else
        initU((U *)(p + 0xF8), 0.03999999910593033f, 0.20000000298023224f, 10000.0f);
    initT((T *)(p + 0x134), 0.20000000298023224f, 0.20000000298023224f, 10000.0f);
    initT((T *)(p + 0x1D4), 0.20000000298023224f, 0.20000000298023224f, 10000.0f);
    initT((T *)(p + 0x14C), 0.20000000298023224f, 0.20000000298023224f, 10000.0f);
}
