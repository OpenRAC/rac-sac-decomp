/* PostAnimCallback__13DeathSparklesP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the sparkles on the first call, then fades the moby out and destroys
 * it when it is fully transparent.
 */

typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;

typedef struct ApeInstance {
    char pad_00[0xA0];
    unsigned long long flags;       /* 0xA0 */
} ApeInstance;

typedef struct Moby {
    char pad_00[0x4C];
    ApeInstance *object;            /* 0x4C */
} Moby;

typedef struct DeathSparkles {
    int unk_00;
    int unk_04;
    const void *vtable;             /* 0x08 */
    int alpha;                      /* 0x0C */
    unsigned char active;           /* 0x10 */
    unsigned char starting;         /* 0x11 */
    const DeathSparklesParams *params;              /* 0x14 */
    const DeathSparklesGhostParams *ghostParams;    /* 0x18 */
} DeathSparkles;

extern void DeathSparkles_Start__FPC4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(const Moby *moby,
    const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void SetBlendAlpha(ApeInstance *self, unsigned char alpha)
{
    self->flags = (self->flags & ~(0xFFULL << 41)) | ((unsigned long long)alpha << 41);
}

void PostAnimCallback__13DeathSparklesP4Moby(DeathSparkles *self, Moby *moby)
{
    if (self->starting) {
        DeathSparkles_Start__FPC4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(moby, self->params, self->ghostParams);
        self->starting = 0;
    }
    self->alpha -= 10;
    if (self->alpha <= 0) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        self->active = 0;
    } else if (moby->object != 0) {
        SetBlendAlpha(moby->object, self->alpha);
    }
}
