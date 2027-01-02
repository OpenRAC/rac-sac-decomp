/* StartLaunch__21ExpatGuardState_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength -- 76 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the dying enemy into the air from where it stands, away from the
 * moby that hit it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Launch {
    int unk_00;
} Launch;

typedef struct EnemyData {
    char pad_00[0x64];
    Launch launch;                          /* 0x64 */
} EnemyData;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_Death {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} ExpatGuardState_Death;

extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *launch, const MATRIX4 *matrix, float unk_2, float unk_3, const VEC4 *pos, const VEC4 *dir, Moby *attacker);

void StartLaunch__21ExpatGuardState_DeathPC4VEC4T1P4Moby14MobyDamageType18MobyDamageStrength(ExpatGuardState_Death *self, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int type, int strength)
{
    Moby *moby = self->machine->moby;

    Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(&moby->data->launch, &moby->matrix, 5.0f * (1.0f / 25.0f), 0.0f, pos, dir, attacker);
}
