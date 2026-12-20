/* CanActivate__18ExpatGondola_Melee -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the gondola state allows activation: a target must be set and the state must not be the 0xFF sentinel, then the ConditionalMelee activation check decides.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_160F10.c.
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

extern int CanActivate__16ConditionalMelee(void *self);

long long CanActivate__18ExpatGondola_Melee(CA_Self *self)
{
    CA_Ctx *ctx = self->owner->moby->ctx;
    long long r;
    int t;

    r = 0;
    if (ctx->target != 0) {
        if (ctx->state != 0xFF) {
            t = CanActivate__16ConditionalMelee(self) != 0;
            r = t;
        }
    }
    return r;
}
