/* Update__10ArenaDeathf -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the hit reaction; when death begins the enemy starts dying and spills
 * its bolts, afterwards the dying update runs.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)(void *self);
} VMethod;

typedef struct ArenaDeathVtbl {
    VMethod methods[12];
    VMethod startDying;         /* 0x60 */
    VMethod dying;              /* 0x68 */
} ArenaDeathVtbl;

typedef struct ArenaData {
    char pad_00[0x2D];
    unsigned char deathPhase;   /* 0x2D */
} ArenaData;

typedef struct ArenaBrain {
    char pad_00[0xC];
    ArenaData *data;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} ArenaBrain;

typedef struct ArenaDeath {
    int field_00;
    ArenaBrain *brain;          /* 0x04 */
    const ArenaDeathVtbl *vtbl; /* 0x08 */
} ArenaDeath;

extern void Update__11ArenaGetHitf(ArenaDeath *self, float elapsed);
extern unsigned int Arena_GetMobyBolts__FPC4Moby(const struct Moby *moby);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const void *matrix, unsigned int bolts);

#define CALL(object, method) \
    (object)->vtbl->method.func((char *)(object) + (object)->vtbl->method.delta)

void Update__10ArenaDeathf(ArenaDeath *self, float elapsed)
{
    ArenaData *data = self->brain->data;
    struct Moby *moby = self->brain->moby;

    Update__11ArenaGetHitf(self, elapsed);
    if (data->deathPhase == 1) {
        CALL(self, startDying);
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(moby, Arena_GetMobyBolts__FPC4Moby(moby));
        data->deathPhase = 2;
    } else if (data->deathPhase == 2) {
        CALL(self, dying);
    }
}
