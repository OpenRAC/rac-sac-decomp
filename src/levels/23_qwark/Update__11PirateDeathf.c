/* Update__11PirateDeathf -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the pirate up when its death animation is done and destroys the moby
 * once the explosion particles are gone.
 */

typedef struct PAR_Group {
    char pad_00[0x24];
    int count; /* 0x24 */
} PAR_Group;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct PirateDeathContext {
    PAR_Group explosion;    /* 0x00 */
    unsigned char exploded; /* 0x28 */
} PirateDeathContext;

typedef struct StateMachine {
    char pad_00[0xC];
    PirateDeathContext *context; /* 0x0C */
    Moby *moby;                  /* 0x10 */
} StateMachine;

typedef struct PirateDeath {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} PirateDeath;

extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const void *matrix, unsigned int id);
extern void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(Moby *moby, void *group);
extern void MOBY_Moved__FP4Moby(Moby *moby);

void Update__11PirateDeathf(PirateDeath *self, float dt)
{
    PirateDeathContext *context = self->machine->context;
    Moby *moby = self->machine->moby;

    if (context->exploded) {
        if (context->explosion.count <= 0) {
            PAR_DestroyGroup__FP9PAR_Group(&context->explosion);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(moby, 0x602E1EE4);
        context->exploded = 1;
        PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(moby, &context->explosion);
        moby->flags |= 0x20;
        MOBY_Moved__FP4Moby(moby);
    }
}
