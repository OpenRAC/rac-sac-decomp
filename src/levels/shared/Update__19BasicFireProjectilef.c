/* Update__19BasicFireProjectilef -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the next projectile when the animation reaches its time and counts it.
 * The time step is not used.
 */

struct Moby;

typedef struct BasicFireProjectileConfig {
    unsigned int anim;       /* 0x00 */
    unsigned int shotCount;  /* 0x04 */
    const float *shotTimes;  /* 0x08 */
    float minSpeed;          /* 0x0C */
    float maxSpeed;          /* 0x10 */
} BasicFireProjectileConfig;

typedef struct BasicFireProjectileData {
    unsigned char shotsFired;  /* 0x00 */
} BasicFireProjectileData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicFireProjectileData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct VTableEntry {
    short delta;
    short index;
    void (*func)(void *self);
} VTableEntry;

typedef struct BasicFireProjectileVTable {
    char pad_00[0x78];
    VTableEntry fire;        /* 0x78 */
} BasicFireProjectileVTable;

typedef struct BasicFireProjectile {
    int unk_00;
    StateMachine *machine;                    /* 0x04 */
    const BasicFireProjectileVTable *vtable;                       /* 0x08 */
    const BasicFireProjectileConfig *config;  /* 0x0C */
    struct BasicFireProjectile *next;         /* 0x10 */
} BasicFireProjectile;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const struct Moby *moby);

void Update__19BasicFireProjectilef(BasicFireProjectile *self, float dt)
{
    BasicFireProjectileData *data = self->machine->data;
    struct Moby *moby = self->machine->moby;

    if (data->shotsFired < self->config->shotCount) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= self->config->shotTimes[data->shotsFired]) {
            self->vtable->fire.func((char *)self + self->vtable->fire.delta);
            data->shotsFired++;
        }
    }
}
