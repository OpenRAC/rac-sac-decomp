/* CanActivate__18ExpatGondola_Chase -- 80 bytes. LEVEL11.REL 0x0D36F0 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: code-generation steering: split expression and redundant
 * copy:: `long long r; int t; r = 0; if (...) { if (...) { t =
 * CanActivate__10BasicChase(self) != 0; r = t; } } return r;`.
 * CanActivate__18ExpatGondola_Melee and
 * CanActivate__21ExpatGondola_BackAway have the identical construct. No
 * such pattern on origin/main.. Without it: every natural form tried (one
 * return of a && b && f(self) != 0, nested ifs returning directly, a long
 * long or int result assigned directly) differs at the epilogue, where the
 * retail leaves the result in a1 and copies it to v0 just before the
 * return.
 *
 * Reports whether the gondola state allows activation: a target must be set
 * and the state must not be the 0xFF sentinel, then the BasicChase
 * activation check decides.
 *
 * Adapted from OpenRAC/rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_160F10.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct CA_Ctx {
    char pad_00[0x8C];
    int state;                  /* 0x8C */
    char pad_90[0x60];
    void *target;               /* 0xF0 */
} CA_Ctx;

typedef struct CA_Moby {
    char pad_00[0x58];
    CA_Ctx *ctx;                /* 0x58 */
} CA_Moby;

typedef struct CA_Owner {
    char pad_00[0x10];
    CA_Moby *moby;              /* 0x10 */
} CA_Owner;

typedef struct CA_Self {
    char pad_00[0x4];
    CA_Owner *owner;            /* 0x04 */
} CA_Self;

extern int CanActivate__10BasicChase(void *self);

long long CanActivate__18ExpatGondola_Chase(CA_Self *self)
{
    CA_Ctx *ctx = self->owner->moby->ctx;
    long long r;
    int t;

    r = 0;
    if (ctx->target != 0) {
        if (ctx->state != 0xFF) {
            t = CanActivate__10BasicChase(self) != 0;
            r = t;
        }
    }
    return r;
}
