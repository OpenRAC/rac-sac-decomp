/* Update__12BalconyDeathf -- 316 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops the enemy until it reaches the floor, runs the blow-up check there, then
 * either destroys it or hides it and tells its balcony that it died.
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

struct Moby {
    char pad_00[0x30];
    VEC3 pos;            /* 0x30 */
    char pad_3C[0x0A];
    unsigned char phase; /* 0x46 */
    char pad_47[0x1D];
    int flags;           /* 0x64 */
};

typedef struct StateMachine {
    char pad_00[0x04];
    void *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BalconyDeathVtbl {
    char pad_00[0x78];
    VirtualSlot blowUpCheck;  /* 0x78 */
    char pad_80[0x08];
    VirtualSlot onHide;       /* 0x88 */
} BalconyDeathVtbl;

typedef struct BalconyDeath {
    char pad_00[0x04];
    StateMachine *machine;        /* 0x04 */
    const BalconyDeathVtbl *vtbl; /* 0x08 */
    char pad_0C[0x0C];
    VEC3 velocity;                /* 0x18 */
    Moby *balcony;                /* 0x24 */
} BalconyDeath;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void GU_Fall__FP4VEC3fT0fii(VEC3 *position, float height, VEC3 *velocity, float gravity, int mask, int flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Balcony_NotifyDied__FP4MobyT0(Moby *balcony, Moby *moby);

void Update__12BalconyDeathf(BalconyDeath *self, float dt)
{
    Moby *moby = self->machine->moby;
    float floor;

    if (moby->phase == 1) {
        unsigned char landed = GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.02f, &floor, 1);

        if (landed) {
            moby->phase = 0;
        } else {
            GU_Fall__FP4VEC3fT0fii(&moby->pos, 0.3f, &self->velocity, 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x28, 0);
        }
    } else if (moby->phase == 0) {
        self->vtbl->blowUpCheck.call((char *)self + self->vtbl->blowUpCheck.delta, moby);
    } else if (moby->phase == 2) {
        if (self->balcony == 0) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        } else {
            self->vtbl->onHide.call((char *)self + self->vtbl->onHide.delta, moby);
            moby->flags = (moby->flags & ~0x10) | 0x20;
            Balcony_NotifyDied__FP4MobyT0(self->balcony, moby);
            moby->phase = 3;
        }
    }
}
