/* CanActivate__12BalconyDeath -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the balcony death state start while its balcony is in one of the two
 * falling modes, and resets the fall: first phase, no velocity.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;  /* 0x45 */
    unsigned char phase; /* 0x46 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x04];
    void *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BalconyDeath {
    char pad_00[0x04];
    StateMachine *machine; /* 0x04 */
    char pad_08[0x10];
    VEC3 velocity;         /* 0x18 */
    Moby *balcony;         /* 0x24 */
} BalconyDeath;

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int CanActivate__12BalconyDeath(BalconyDeath *self)
{
    Moby *moby = self->machine->moby;

    if (self->balcony != 0 && (self->balcony->mode == 2 || self->balcony->mode == 3)) {
        moby->phase = 1;
        SetVector(&self->velocity, 0.0f, 0.0f, 0.0f);
        return 1;
    }
    return 0;
}
