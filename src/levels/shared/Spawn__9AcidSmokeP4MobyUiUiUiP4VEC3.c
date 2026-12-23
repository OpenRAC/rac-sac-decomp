/* Spawn__9AcidSmokeP4MobyUiUiUiP4VEC3 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the smoke on a moby: when the effect cannot be set up it is killed at
 * once, otherwise its owner, parameters, timers and offset are stored.
 */

struct Moby;

typedef struct VEC3 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
} VEC3;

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
    float unk_0C;                           /* 0x0C */
    float unk_10;                           /* 0x10 */
    float unk_14;                           /* 0x14 */
    unsigned int unk_18;                    /* 0x18 */
    unsigned int unk_1C;                    /* 0x1C */
    VEC3 offset;                            /* 0x20 */
    struct Moby *moby;                      /* 0x2C */
    unsigned int active;                    /* 0x30 */
} AcidSmoke;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Spawn__9AcidSmokeP4MobyUiUiUiP4VEC3(AcidSmoke *self, struct Moby *moby, unsigned int active,
                                         unsigned int a3, unsigned int a4, VEC3 *offset)
{
    if (!self->vtable->start.call((char *)self + self->vtable->start.offset, moby)) {
        self->vtable->kill.call((char *)self + self->vtable->kill.offset, moby);
        return;
    }
    self->unk_0C = self->unk_10 = self->unk_14 = 0.0f;
    self->moby = moby;
    self->active = active;
    self->unk_18 = a3;
    self->unk_1C = a4;
    CopyVec3(&self->offset, offset);
}
