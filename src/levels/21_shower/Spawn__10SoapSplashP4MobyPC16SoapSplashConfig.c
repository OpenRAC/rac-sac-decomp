/* Spawn__10SoapSplashP4MobyPC16SoapSplashConfig -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the moby and config pointers, copies the config's first word, runs the setup hook and clears the counter.
 */

struct Moby;

typedef struct SoapSplashConfig {
    int first;
} SoapSplashConfig;

typedef struct SoapSplashVtable {
    char pad_00[0x18];
    short adjustment;           /* 0x18 */
    char pad_1a[2];
    int (*setup)(void *self, struct Moby *moby);    /* 0x1C */
} SoapSplashVtable;

typedef struct SoapSplash {
    char pad_00[0x8];
    const SoapSplashVtable *vtable; /* 0x08 */
    const SoapSplashConfig *config; /* 0x0C */
    int counter;                /* 0x10 */
    int first;                  /* 0x14 */
    struct Moby *moby;               /* 0x18 */
} SoapSplash;

void Spawn__10SoapSplashP4MobyPC16SoapSplashConfig(SoapSplash *self, struct Moby *moby, const SoapSplashConfig *config)
{
    self->config = config;
    self->moby = moby;
    self->first = config->first;
    self->vtable->setup((char *)self + self->vtable->adjustment, moby);
    self->counter = 0;
}
