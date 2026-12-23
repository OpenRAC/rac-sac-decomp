/* MOBY_DestroyMoby__FP4MobybN21 -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys an active moby: stops its sounds, runs the destroy handler of its
 * type and deactivates it. On request it also awards experience, spawns bolts
 * and counts the death.
 */

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
    int unk_14;
    void (*destroy)(Moby *self);    /* 0x18 */
    char pad_1C[0x2F];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x18];
    unsigned int spawnId;           /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
};

extern void (*D_L01_00254FA4)(int xp);

extern void MOBY_StopLoopingEventSounds__FP4Moby(Moby *self);
extern void MOBY_SetActive__FP4Mobyb(Moby *self, int active);
extern void MOBY_DestroyMobyFinal__FP4Mobyb(Moby *self, int final);
extern void MOBY_SetDestroyed__FP4MobyUi(Moby *self, unsigned int value);
extern int MOBY_GetExpValue__FPC4Moby(const Moby *self);
extern void GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv(void);
extern void MOBY_SpawnBolts__FP4Moby(Moby *self);
extern int MOBY_GetDeathCount__FPC4MobyPUi(const Moby *self, unsigned int *index);
extern void MOBY_IncrementDeathCount__FUii(unsigned int index, int count);
extern void MOBY_IncrementDeathCountForSpawnedEnemy__FPC8MobyType(const MobyType *type);

void MOBY_DestroyMoby__FP4MobybN21(Moby *self, int giveXp, int spawnBolts, int countDeath)
{
    if (self->flags & 1) {
        MOBY_StopLoopingEventSounds__FP4Moby(self);
        self->type->destroy(self);
        MOBY_SetActive__FP4Mobyb(self, 0);
        if (self->type->info != 0 && (self->type->info->flags & 0x80)) {
            MOBY_DestroyMobyFinal__FP4Mobyb(self, 1);
        } else {
            MOBY_SetDestroyed__FP4MobyUi(self, 3);
        }
        if (giveXp && self->type->category == 1 && D_L01_00254FA4 != 0) {
            D_L01_00254FA4(MOBY_GetExpValue__FPC4Moby(self));
            GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv();
        }
        if (spawnBolts) {
            MOBY_SpawnBolts__FP4Moby(self);
        }
        if (countDeath) {
            if (self->spawnId != 0) {
                unsigned int index = 0x100;
                unsigned char count = MOBY_GetDeathCount__FPC4MobyPUi(self, &index);

                MOBY_IncrementDeathCount__FUii(index, count);
            } else {
                MOBY_IncrementDeathCountForSpawnedEnemy__FPC8MobyType(self->type);
            }
        }
    }
}
