/* CanActivate__18ExpatGondola_Chase -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the gondola state allows activation: a target must be
 * set and the state must not be the 0xFF sentinel, then the basic chase
 * activation check decides.
 *
 * Adapted from src/levels/11_gondola/CanActivate__18ExpatGondola_Melee.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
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
