/* Spawn__13DeathSparklesP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death effect on a moby: gives out its bolts, resets its fade and
 * registers the effect with it. The result of the attach call is not used.
 */

typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
} Moby;

typedef struct DeathEffectVtable {
    char pad_00[0x10];
    short killOffset;               /* 0x10 */
    short killIndex;
    void (*kill)(void *self, Moby *moby);       /* 0x14 */
    short attachOffset;             /* 0x18 */
    short attachIndex;
    int (*attach)(void *self, Moby *moby);      /* 0x1C */
    short detachOffset;             /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, Moby *moby);      /* 0x24 */
} DeathEffectVtable;

typedef struct DeathSparkles {
    int unk_00;
    int unk_04;
    const DeathEffectVtable *vtable;        /* 0x08 */
    int alpha;                      /* 0x0C */
    unsigned char active;           /* 0x10 */
    unsigned char starting;         /* 0x11 */
    const DeathSparklesParams *params;              /* 0x14 */
    const DeathSparklesGhostParams *ghostParams;    /* 0x18 */
} DeathSparkles;

extern void MOBY_SpawnBolts__FP4Moby(Moby *moby);

void Spawn__13DeathSparklesP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(DeathSparkles *self, Moby *moby,
    const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams)
{
    self->active = 1;
    self->starting = 1;
    MOBY_SpawnBolts__FP4Moby(moby);
    moby->unk_68 = 0xFFFFFFFF;
    moby->flags |= 0x40;
    self->params = params;
    self->ghostParams = ghostParams;
    self->alpha = 255;
    self->vtable->attach((char *)self + self->vtable->attachOffset, moby);
}
