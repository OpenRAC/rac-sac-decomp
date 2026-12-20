/* CanActivate__18Doppleganger_Chase -- 80 bytes. LEVEL19.REL 0x0D82B8 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias/copy:: `long long r; int t; r = 0;... t =
 * CanActivate__10BasicChase(self) != 0; r = t;`. Without it: direct `r =
 * f(self) != 0` or `return f(self) != 0`: 0/2 exact, first difference at
 * body byte 0x18, 76 vs 80 bytes (retail keeps r in $a1 and moves it to $v0
 * at the end).
 *
 * Reports whether the doppleganger is active and in the required mode, then
 * the BasicChase activation check decides.
 *
 * Adapted from OpenRAC/rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_160F10.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct CA_Ctx {
    char pad_00[0x3D];
    unsigned char active;       /* 0x3D */
    char pad_3E[0x16];
    int mode;                   /* 0x54 */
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

long long CanActivate__18Doppleganger_Chase(CA_Self *self)
{
    CA_Ctx *ctx = self->owner->moby->ctx;
    long long r;
    int t;

    r = 0;
    if (ctx->active != 0) {
        if (ctx->mode == 3) {
            t = CanActivate__10BasicChase(self) != 0;
            r = t;
        }
    }
    return r;
}
