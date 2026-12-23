/* DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a death sparkle effect on a moby in the first free slot of the
 * pool, unless the limit of live effects is already reached.
 */

#define MAX_DEATH_SPARKLES 31

typedef struct Moby Moby;
typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;

typedef struct DeathSparkles {
    char pad_00[0x10];
    unsigned char active; /* +0x10 */
    char pad_11[0xB];
} DeathSparkles; /* 0x1C */

extern unsigned int D_L03_00296D60;
extern DeathSparkles D_L03_003DAED0[MAX_DEATH_SPARKLES];

extern void Spawn__13DeathSparklesP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
    DeathSparkles *self, Moby *moby, const DeathSparklesParams *params,
    const DeathSparklesGhostParams *ghostParams);

static __inline__ int IsActive(const DeathSparkles *self)
{
    return self->active;
}

void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
    Moby *moby, const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams)
{
    unsigned int i;

    if (D_L03_00296D60 < MAX_DEATH_SPARKLES - 1) {
        D_L03_00296D60++;
        for (i = 0; i < MAX_DEATH_SPARKLES; i++) {
            if (!IsActive(&D_L03_003DAED0[i]))
                break;
        }
        if (i != MAX_DEATH_SPARKLES) {
            Spawn__13DeathSparklesP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
                &D_L03_003DAED0[i], moby, params, ghostParams);
        }
    }
}
