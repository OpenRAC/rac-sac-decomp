/* DirtTrail_UpdateEmitter__FP15DirtTrailTroupePfPC4VEC3f -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts an emitter's timer down and emits a particle each time it runs out,
 * after which the timer restarts at a random delay.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DirtTrailConfig {
    char pad_00[0x20];
    float minDelay;                 /* 0x20 */
    float maxDelay;                 /* 0x24 */
} DirtTrailConfig;

typedef struct DirtTrailTroupe {
    char pad_00[0x4C];
    const DirtTrailConfig *config;  /* 0x4C */
} DirtTrailTroupe;

extern unsigned char D_L27_0020C1B0;
extern int rand(void);
extern void DirtTrail_Emit__FP15DirtTrailTroupePC4VEC3(DirtTrailTroupe *self, const VEC3 *pos);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void DirtTrail_UpdateEmitter__FP15DirtTrailTroupePfPC4VEC3f(DirtTrailTroupe *self, float *timer, const VEC3 *pos, float dt)
{
    const DirtTrailConfig *config;

    if (!D_L27_0020C1B0)
        return;
    config = self->config;
    *timer -= dt;
    if (*timer <= 0.0f) {
        *timer = RandomRange(config->minDelay, config->maxDelay);
        DirtTrail_Emit__FP15DirtTrailTroupePC4VEC3(self, pos);
    }
}
