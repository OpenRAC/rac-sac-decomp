/* GetDesiredState__19BasicFireProjectile -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves on to the next state once every shot was fired and the animation is
 * done, restarting this state when it follows itself; until then the current
 * state of the machine is kept.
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


typedef struct VTableEntry {
    short delta;
    short index;
    void (*func)(void *self);
} VTableEntry;

typedef struct BasicFireProjectileVTable {
    char pad_00[0x20];
    VTableEntry begin;       /* 0x20 */
} BasicFireProjectileVTable;

typedef struct StateMachine {
    int unk_00;
    struct BasicFireProjectile *current;  /* 0x04 */
    int unk_08;
    BasicFireProjectileData *data;        /* 0x0C */
    struct Moby *moby;                    /* 0x10 */
} StateMachine;

typedef struct BasicFireProjectile {
    int unk_00;
    StateMachine *machine;                    /* 0x04 */
    const BasicFireProjectileVTable *vtable;                       /* 0x08 */
    const BasicFireProjectileConfig *config;  /* 0x0C */
    struct BasicFireProjectile *next;         /* 0x10 */
} BasicFireProjectile;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);

BasicFireProjectile *GetDesiredState__19BasicFireProjectile(BasicFireProjectile *self)
{
    BasicFireProjectileData *data = self->machine->data;
    struct Moby *moby = self->machine->moby;

    if (data->shotsFired == self->config->shotCount && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (self->next == self)
            self->vtable->begin.func((char *)self + self->vtable->begin.delta);
        return self->next;
    }
    return self->machine->current;
}
