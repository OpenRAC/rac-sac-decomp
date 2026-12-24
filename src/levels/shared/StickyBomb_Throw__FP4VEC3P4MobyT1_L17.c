/* StickyBomb_Throw__FP4VEC3P4MobyT1 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases a sticky bomb with the velocity of its vehicle plus a part of the
 * throw velocity; a bomb held by the player is handed over to the target.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;
struct StickyBombContent;

typedef struct StickyBombVtbl {
    char pad_00[0x18];
    short attachOffset;         /* 0x18 */
    int (*attach)(void *self, struct Moby *target); /* 0x1C */
    short detachOffset;         /* 0x20 */
    int (*detach)(void *self, struct Moby *target); /* 0x24 */
} StickyBombVtbl;

typedef struct StickyBombContent {
    char pad_00[8];
    const StickyBombVtbl *vtbl; /* 0x08 */
    struct Moby *bomb;          /* 0x0C */
    VEC3 velocity;              /* 0x10 */
    struct Moby *target;        /* 0x1C */
} StickyBombContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    StickyBombContent *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                /* 0x70 */
} Moby;

typedef struct Vehicle {
    char pad_00[0x44];
    VEC3 velocity;              /* 0x44 */
} Vehicle;

extern Moby *g_cvPMoby;
extern Vehicle *StickyBomb_GetVehicle__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static __inline__ void Detach(StickyBombContent *content, Moby *target)
{
    content->vtbl->detach((char *)content + content->vtbl->detachOffset, target);
}

static __inline__ void Attach(StickyBombContent *content, Moby *target)
{
    content->vtbl->attach((char *)content + content->vtbl->attachOffset, target);
}

void StickyBomb_Throw__FP4VEC3P4MobyT1(VEC3 *velocity, Moby *bomb, Moby *target)
{
    StickyBombContent *content = bomb->state;
    Vehicle *vehicle;

    if (target != 0) {
        vehicle = StickyBomb_GetVehicle__FP4Moby(target);
    } else {
        vehicle = StickyBomb_GetVehicle__FP4Moby(content->target);
    }
    Copy(&content->velocity, &vehicle->velocity);
    AddScaled(&content->velocity, velocity, 0.3f);
    Detach(content, content->target);
    if (content->target == g_cvPMoby) {
        content->target = target;
        Attach(content, target);
        bomb->mode = 5;
        bomb->timer = 2.0f;
    } else {
        bomb->mode = 2;
    }
}
