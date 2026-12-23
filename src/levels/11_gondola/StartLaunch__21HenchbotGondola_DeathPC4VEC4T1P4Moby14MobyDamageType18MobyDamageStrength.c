/* StartLaunch__21HenchbotGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the dying enemy into the air, away from the moby that hit it, and blends
 * to the first launch animation.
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

extern const float D_L11_002C56B0[];
extern const float D_L11_002C56B8[];

extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *launch, const MATRIX4 *matrix, float field_2, float field_3, const VEC4 *pos, const VEC4 *dir, Moby *attacker);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void StartLaunch__21HenchbotGondola_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(HenchbotGondola_Death *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type, int strength)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;
    LaunchAnims anims;

    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(&data->launch, &moby->matrix, D_L11_002C56B0[data->kind], D_L11_002C56B8[data->kind], pos, dir, attacker);
    anims = D_L11_002C5680;
    moby->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims.start, anims.blend * 0.01f, 0, 1, 0.0f);
}
