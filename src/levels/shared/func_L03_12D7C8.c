/* func_L03_12D7C8 -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the shock waves of every wave type. A wave is a set of 32 rings with growing radii: the wave
 * loses strength, pushes the rings that are near its front upward, and gravity and the speed of a
 * ring change its height. Every ring that stands out is drawn, first the outside and then the
 * inside; the last visible ring gives the radius for the callback or for the damage. A wave
 * without strength and without a visible ring goes back to the free list.
 * Behind the distance of the front the source tests whether the wave is the only one of its list;
 * the result is never read and the compiler removes the test. Its trace: the inner radius is
 * loaded once and copied to a second register, and both copies are used. The previous wave is
 * stored in both branches that keep the wave; the retail code also sets it on each of these paths.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct WaveConfig {
    float innerRadius;              /* 0x00 */
    float outerRadius;              /* 0x04 */
    char pad_08[4];
    float gravity;                  /* 0x0C */
    float force;                    /* 0x10 */
    float width;                    /* 0x14 */
    char pad_18[0x10];
    float minForce;                 /* 0x28 */
    float visibleHeight;            /* 0x2C */
} WaveConfig;

typedef struct WaveRing {
    char pad_00[8];
    float speed;                    /* 0x08 */
    float height;                   /* 0x0C */
    char pad_10[4];
} WaveRing;

typedef struct Wave {
    WaveRing rings[32];             /* 0x000 */
    VEC3 center;                    /* 0x280 */
    const WaveConfig *config;       /* 0x28C */
    float fadeStep;                 /* 0x290 */
    float strength;                 /* 0x294 */
    float damage;                   /* 0x298 */
    Moby *source;                   /* 0x29C */
    void (*callback)(Moby *source, const VEC3 *center, float radius);   /* 0x2A0 */
    struct Wave *next;              /* 0x2A4 */
} Wave;

typedef struct WaveList {
    Wave *first;                    /* 0x00 */
    Wave *free;                     /* 0x04 */
} WaveList;

typedef struct WaveType {
    struct WaveType *next;          /* 0x00 */
    char pad_04[8];
    WaveList *waves;                /* 0x0C */
    int count;                      /* 0x10 */
} WaveType;

typedef struct WaveSystem {
    char pad_00[8];
    WaveType *types;                /* 0x08 */
    char pad_0C[0x10];
    unsigned int material;          /* 0x1C */
} WaveSystem;

extern void func_L03_18CB30(unsigned int material, const WaveConfig *config, const VEC3 *pos, const WaveRing *ring, float radius, int inside);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *source, unsigned int formFlags, unsigned int typeFlags,
    unsigned int ignoreFlags, int type, int strength, unsigned int groups);

void func_L03_12D7C8(WaveSystem *self)
{
    WaveType *type;

    for (type = self->types; type; type = type->next) {
        WaveList *list = type->waves;
        int count = type->count;
        Wave *previous = 0;
        Wave *wave;
        Wave *next;

        for (wave = list->first; wave; wave = next) {
            float strength = wave->strength;
            float push = 0.0f;
            const WaveConfig *config;
            float radius;
            float front;
            float step;
            float inner;
            float inverseWidth;
            int visible;
            int onlyWave;
            int last;
            int i;

            next = wave->next;
            wave->strength = strength - wave->fadeStep;
            config = wave->config;
            if (strength > 0.0f) {
                float scale = (1.0f - config->minForce) * strength + config->minForce;

                push = scale * scale * config->force;
            }
            front = (config->innerRadius - config->outerRadius) * strength + config->outerRadius;
            onlyWave = previous == 0 && next == 0 && count == 1;
            inner = config->innerRadius;
            step = (config->outerRadius - inner) / 31.0f;
            inverseWidth = 1.0f / config->width;
            radius = inner;
            for (i = 0; i < 32; i++) {
                WaveRing *ring = &wave->rings[i];

                if (push > 0.0f) {
                    float distance = __builtin_fabsf(radius - front);

                    if (distance < config->width)
                        ring->speed += push * (1.0f - distance * inverseWidth);
                }
                if (ring->height > 0.0f)
                    ring->speed += config->gravity;
                ring->height += ring->speed;
                radius += step;
            }
            visible = 0;
            last = 0;
            for (i = 0; i < 32; i++) {
                WaveRing *ring = &wave->rings[i];

                if (ring->height > config->visibleHeight) {
                    last = i;
                    visible = 1;
                    func_L03_18CB30(self->material, wave->config, &wave->center, ring, inner + step * last, 0);
                }
            }
            if (!visible) {
                if (!(wave->strength > 0.0f)) {
                    if (previous)
                        previous->next = next;
                    else
                        list->first = next;
                    count--;
                    wave->next = list->free;
                    list->free = wave;
                } else
                    previous = wave;
            } else {
                for (i = 0; i <= last; i++) {
                    WaveRing *ring = &wave->rings[i];

                    if (ring->height > config->visibleHeight)
                        func_L03_18CB30(self->material, wave->config, &wave->center, ring, inner + step * i, 1);
                }
                if (wave->callback)
                    wave->callback(wave->source, &wave->center, inner + step * last);
                else if (wave->damage != 0.0f)
                    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
                        &wave->center, inner + step * last, wave->damage, wave->source, 0x29, 1, 0xAE3E, 0, 2, 0);
                previous = wave;
            }
        }
        type->count = count;
    }
}
