/* Update__13AcidSmokeType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the life of the acid smoke clouds and stops those that run out.
 */

struct AcidSmoke;

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    int (*fn)(void *self, int handle);     /* 0x04 */
} VMethod;

typedef struct AcidSmoke {
    char pad_00[0x8];
    const VMethod *vtbl;                    /* 0x08 */
    char pad_0C[0x20];
    int handle;                             /* 0x2C */
    int life;                               /* 0x30 */
} AcidSmoke;

extern AcidSmoke D_L07_0039D1D8[4];
extern int D_L07_0025C544;

static __inline__ void UpdateSmoke(AcidSmoke *smoke)
{
    if (smoke->life != 0 && --smoke->life == 0) {
        const VMethod *stop = &smoke->vtbl[4];

        stop->fn((char *)smoke + stop->delta, smoke->handle);
        D_L07_0025C544--;
    }
}

void Update__13AcidSmokeType(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        UpdateSmoke(&D_L07_0039D1D8[i]);
    }
}
