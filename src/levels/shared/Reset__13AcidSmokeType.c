/* Reset__13AcidSmokeType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills every smoke effect of the pool that is still active.
 */

struct Moby;

/* One entry of the virtual table; the kill method returns nothing. */
typedef struct VMethod {
    short offset;                           /* 0x0 */
    short index;                            /* 0x2 */
    int (*call)();                          /* 0x4 */
} VMethod;

typedef struct VMethodKill {
    short offset;                           /* 0x0 */
    short index;                            /* 0x2 */
    void (*call)(void *self, struct Moby *moby); /* 0x4 */
} VMethodKill;

typedef struct AcidSmokeVtable {
    VMethod unk_00[2];                      /* 0x00 */
    VMethodKill kill;                       /* 0x10 */
    VMethod start;                          /* 0x18 */
    VMethod stop;                           /* 0x20 */
} AcidSmokeVtable;

typedef struct AcidSmoke {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const AcidSmokeVtable *vtable;          /* 0x08 */
    char pad_0C[0x20];
    struct Moby *moby;                      /* 0x2C */
    int active;                             /* 0x30 */
} AcidSmoke;

extern AcidSmoke D_L07_0039D1D8[4];

static __inline__ void KillActive(AcidSmoke *self)
{
    if (self->active) {
        self->vtable->kill.call((char *)self + self->vtable->kill.offset, self->moby);
        self->vtable->stop.call((char *)self + self->vtable->stop.offset, self->moby);
    }
}

void Reset__13AcidSmokeType(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++)
        KillActive(&D_L07_0039D1D8[i]);
}
