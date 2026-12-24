/* Spawn__8MobyGlowP4MobyPC14MobyGlowParamsUiPCUc -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the glow on a moby with the given material, or the common one when it
 * is zero; the glow ends at once when the moby takes no more effects.
 */

struct Moby;
struct MobyGlowParams;

/* One virtual method: the adjustment of the object pointer, then the code. */
typedef struct EffectMethod {
    short delta;
    short index;
    int (*call)(void *self, struct Moby *moby);
} EffectMethod;

typedef struct EffectKillMethod {
    short delta;
    short index;
    void (*call)(void *self, struct Moby *moby);
} EffectKillMethod;

typedef struct EffectVtable {
    EffectMethod reserved[2];       /* 0x00 */
    EffectKillMethod killEffect;    /* 0x10 */
    EffectMethod attach;            /* 0x18 */
    EffectMethod detach;            /* 0x20 */
} EffectVtable;

#define CALL_EFFECT(object, method, moby) \
    ((object)->vtable->method.call((char *)(object) + (object)->vtable->method.delta, (moby)))

typedef struct MobyGlow {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
    const struct MobyGlowParams *params; /* 0x0C */
    const unsigned char *bones;     /* 0x10 */
    unsigned int material;          /* 0x14 */
    struct Moby *moby;              /* 0x18 */
    unsigned char active;           /* 0x1C */
} MobyGlow;

extern unsigned int D_L01_003B1240;

void Spawn__8MobyGlowP4MobyPC14MobyGlowParamsUiPCUc(MobyGlow *self, struct Moby *moby,
    const struct MobyGlowParams *params, unsigned int material, const unsigned char *bones)
{
    if (!CALL_EFFECT(self, attach, moby)) {
        CALL_EFFECT(self, killEffect, moby);
        return;
    }
    self->moby = moby;
    self->params = params;
    self->active = 1;
    self->bones = bones;
    if (material != 0)
        self->material = material;
    else
        self->material = D_L01_003B1240;
}
