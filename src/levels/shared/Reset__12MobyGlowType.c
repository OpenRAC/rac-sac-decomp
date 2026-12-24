/* Reset__12MobyGlowType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends every active glow and takes it off its moby.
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

extern MobyGlow D_L01_003B1040[16];

void Reset__12MobyGlowType(void *self)
{
    int i;

    for (i = 0; i < 16; i++) {
        MobyGlow *glow = &D_L01_003B1040[i];

        if (glow->active) {
            CALL_EFFECT(glow, killEffect, glow->moby);
            CALL_EFFECT(glow, detach, glow->moby);
        }
    }
}
