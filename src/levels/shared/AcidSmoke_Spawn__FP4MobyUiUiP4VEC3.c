/* AcidSmoke_Spawn__FP4MobyUiUiP4VEC3 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts acid smoke on an object in the first free slot, unless three are running or
 * the object cannot take the effect.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;
struct AcidSmoke;

/* The virtual table; every entry holds an adjustment of the object and a function. */
typedef struct AcidSmokeVTable {
    int unk_00[4];                          /* 0x00 */
    short killDelta;                        /* 0x10 */
    short killIndex;                        /* 0x12 */
    void (*kill)(void *self, struct Moby *moby); /* 0x14 */
    short attachDelta;                      /* 0x18 */
    short attachIndex;                      /* 0x1A */
    int (*attach)(void *self, struct Moby *moby); /* 0x1C */
} AcidSmokeVTable;

typedef struct AcidSmoke {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const AcidSmokeVTable *vtable;          /* 0x08 */
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int time;                               /* 0x14 */
    unsigned int fadeTime;                  /* 0x18 */
    unsigned int unk_1C;                    /* 0x1C */
    VEC3 offset;                            /* 0x20 */
    struct Moby *moby;                      /* 0x2C */
    unsigned int duration;                  /* 0x30 */
} AcidSmoke;

extern unsigned int D_L07_0025C544;
extern AcidSmoke D_L07_0039D1D8[4];

static __inline__ int IsActive(const AcidSmoke *self)
{
    return self->duration != 0;
}

static __inline__ int Attach(AcidSmoke *self, struct Moby *moby)
{
    return self->vtable->attach((char *)self + self->vtable->attachDelta, moby);
}

static __inline__ void KillEffect(AcidSmoke *self, struct Moby *moby)
{
    self->vtable->kill((char *)self + self->vtable->killDelta, moby);
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Start(AcidSmoke *self, struct Moby *moby, unsigned int duration, unsigned int fadeTime,
    unsigned int arg, const VEC3 *offset)
{
    self->moby = moby;
    self->duration = duration;
    self->fadeTime = fadeTime;
    self->unk_1C = arg;
    self->time = 0;
    self->unk_10 = 0;
    self->unk_0C = 0;
    VEC_Copy(&self->offset, offset);
}

/* Attaches the effect to the object and starts it, or drops it when that fails. */
static __inline__ void StartOn(AcidSmoke *smoke, struct Moby *moby, unsigned int duration, unsigned int fadeTime,
    unsigned int arg, const VEC3 *offset)
{
    if (!Attach(smoke, moby)) {
        KillEffect(smoke, moby);
    } else {
        Start(smoke, moby, duration, fadeTime, arg, offset);
    }
}

void AcidSmoke_Spawn__FP4MobyUiUiP4VEC3(struct Moby *moby, unsigned int duration, unsigned int arg, VEC3 *offset)
{
    unsigned int i;

    if (D_L07_0025C544 < 3) {
        D_L07_0025C544++;
        for (i = 0; i < 4; i++) {
            if (!IsActive(&D_L07_0039D1D8[i])) {
                break;
            }
        }
        if (i != 4) {
            unsigned int fadeTime = duration * 0.75f;

            StartOn(&D_L07_0039D1D8[i], moby, duration, fadeTime, arg, offset);
        }
    }
}
