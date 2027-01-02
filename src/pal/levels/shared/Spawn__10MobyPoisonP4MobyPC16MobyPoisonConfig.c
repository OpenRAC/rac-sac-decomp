/* Spawn__10MobyPoisonP4MobyPC16MobyPoisonConfig -- 184 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the poison effect on a moby for the configured time, at most one
 * minute; when the moby takes no more effects the poison ends at once.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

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

typedef struct MobyPoisonConfig {
    unsigned int duration;          /* 0x00 */
    float damage;                   /* 0x04 */
    int strength;                   /* 0x08 */
    unsigned int gadget;            /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} MobyPoisonConfig;

typedef struct MobyPoison {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
    const MobyPoisonConfig *config; /* 0x0C */
    float emitted;                  /* 0x10 */
    float damage;                   /* 0x14 */
    int strength;                   /* 0x18 */
    unsigned int gadget;            /* 0x1C */
    struct PLAYER *player;          /* 0x20 */
    int timeLeft;                   /* 0x24 */
    Moby *moby;                     /* 0x28 */
} MobyPoison;

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

void Spawn__10MobyPoisonP4MobyPC16MobyPoisonConfig(MobyPoison *self, Moby *moby, const MobyPoisonConfig *config)
{
    unsigned int longest;

    if (!CALL_EFFECT(self, attach, moby)) {
        self->moby = 0;
        self->timeLeft = 1;
        return;
    }
    self->moby = moby;
    self->config = config;
    longest = 1500;
    self->timeLeft = *Min(&config->duration, &longest);
    self->emitted = 0.0f;
    self->gadget = config->gadget;
    self->player = config->player;
    self->damage = config->damage;
    self->strength = config->strength;
    moby->flags |= 0x4000;
}
