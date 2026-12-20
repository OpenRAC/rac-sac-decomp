/* Spawn__10SoapSplashP4MobyPC16SoapSplashConfig -- 72 bytes. LEVEL21.REL 0x14B378 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 2 of 18 words differ.
 * Retail stores the config pointer before the moby pointer, directly after
 * the saved-register setup. The compiled code emits the two stores in the
 * opposite order even though the source writes config first. This is store
 * scheduling.
 *
 * Initialises a soap splash effect: stores the config and owning moby
 * pointers, copies the config's first word, calls the virtual setup hook
 * with the adjusted this pointer, and clears the counter.
 *
 * Reopen by moving the moby store below the copy of the config's first
 * word, so the config store is the only pointer store ahead of the vtable
 * lookup and the scheduler sees a different store sequence.
 */
/* Spawn__10SoapSplashP4MobyPC16SoapSplashConfig -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the moby and config pointers, copies the config's first word, runs the setup hook and clears the counter.
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Terminate__12StateMachine.c.
 */

typedef struct SoapSplashConfig {
    int first;
} SoapSplashConfig;

typedef struct SoapSplashVtable {
    char pad_00[0x18];
    short adjustment;           /* 0x18 */
    char pad_1a[2];
    void (*setup)(void *self);  /* 0x1C */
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
    self->vtable->setup((char *)self + self->vtable->adjustment);
    self->counter = 0;
}
