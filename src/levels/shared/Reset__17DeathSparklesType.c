/* Reset__17DeathSparklesType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends every active death effect of the pool and clears the count of effects.
 * The result of the detach call is not used.
 */

typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;
typedef struct Moby Moby;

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

/* The effects that can run at one time. */
typedef struct DeathSparklesPool {
    DeathSparkles effects[31];      /* 0x00 */
} DeathSparklesPool;

extern DeathSparklesPool D_L03_003DAED0;
extern int D_L03_00296D60;

/* Ends an effect if it is running. */
static __inline__ void Kill(DeathSparkles *effect)
{
    if (effect->active) {
        effect->vtable->kill((char *)effect + effect->vtable->killOffset, 0);
        effect->vtable->detach((char *)effect + effect->vtable->detachOffset, 0);
    }
}

void Reset__17DeathSparklesType(void *self)
{
    unsigned int i;

    for (i = 0; i < 31; i++) {
        Kill(&D_L03_003DAED0.effects[i]);
    }
    D_L03_00296D60 = 0;
}
