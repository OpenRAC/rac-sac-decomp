/* End__12BalconyDeath -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the enemy back on its balcony when the death ends: position of the
 * balcony, facing away from its side axis, upright, visible and in phase 0.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
typedef struct Moby Moby;

typedef struct VirtualSlot {
    short delta;
    short index;
    void (*call)(void *self, Moby *moby);
} VirtualSlot;

typedef struct Row {
    VEC3 v;
    float w;
} Row;

struct Moby {
    Row right;            /* 0x00 */
    Row up;               /* 0x10 */
    Row forward;          /* 0x20 */
    Row pos;              /* 0x30 */
    char pad_40[0x06];
    unsigned char phase;  /* 0x46 */
    char pad_47[0x1D];
    int flags;            /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x04];
    void *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BalconyDeathVtbl {
    char pad_00[0x90];
    VirtualSlot onRespawn; /* 0x90 */
} BalconyDeathVtbl;

typedef struct BalconyDeath {
    char pad_00[0x04];
    StateMachine *machine;        /* 0x04 */
    const BalconyDeathVtbl *vtbl; /* 0x08 */
    char pad_0C[0x18];
    Moby *balcony;                /* 0x24 */
} BalconyDeath;

extern const VEC3 G_UpVector;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVector(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void CrossProduct(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void End__12BalconyDeath(BalconyDeath *self)
{
    Moby *moby = self->machine->moby;

    if (!(moby->flags & 8)) {
        self->vtbl->onRespawn.call((char *)self + self->vtbl->onRespawn.delta, moby);
        CopyVector(&moby->pos.v, &self->balcony->pos.v);
        NegateVector(&moby->forward.v, &self->balcony->right.v);
        CopyVector(&moby->up.v, &G_UpVector);
        CrossProduct(&moby->right.v, &G_UpVector, &moby->forward.v);
        moby->right.w = 0.0f;
        moby->up.w = 0.0f;
        moby->forward.w = 0.0f;
        moby->pos.w = 1.0f;
        moby->flags &= ~0x20;
        moby->phase = 0;
    }
}
