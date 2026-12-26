/* Update__21HenchbotGondola_Deathf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries on with the launch of the dying enemy; once it is over the enemy blows
 * up, the dynamite carrier leaving its dynamite behind.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct LaunchAnims {
    unsigned char start;                    /* 0x0 */
    unsigned char loop;                     /* 0x1 */
    unsigned char land;                     /* 0x2 */
    unsigned char blend;                    /* 0x3: in hundredths of a second */
} LaunchAnims;

typedef struct Launch {
    int field_00;
} Launch;

typedef struct EnemyData {
    char pad_00[0x28];
    int kind;                               /* 0x28 */
    char pad_2C[0x14];
    Launch launch;                          /* 0x40 */
} EnemyData;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Death {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} HenchbotGondola_Death;

extern const LaunchAnims D_L11_002C5680;

extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(Launch *launch, Moby *moby, float speed, unsigned char *phase, LaunchAnims anims);
extern void HenchbotDynamite_Spawn__FP4Mobyf(Moby *moby, float height);
extern void HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(Moby *moby, int boom);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Update__21HenchbotGondola_Deathf(HenchbotGondola_Death *self, float dt)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;
    LaunchAnims anims = D_L11_002C5680;

    if (Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(&data->launch, moby, 0.4f, &moby->phase, anims)) {
        if (data->kind == 1)
            HenchbotDynamite_Spawn__FP4Mobyf(moby, moby->matrix.row[3].y);
        HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(moby, 0);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
