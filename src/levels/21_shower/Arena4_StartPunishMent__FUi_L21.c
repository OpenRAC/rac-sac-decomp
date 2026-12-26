/* Arena4_StartPunishMent__FUi -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces the running wave of the arena by its punishment wave, which takes over
 * the links of the wave it replaces.
 */

struct Moby;

typedef struct WaveParams {
    int unk_00;
    int unk_04;                             /* 0x04 */
    char pad_08[8];
    int unk_10;                             /* 0x10 */
    struct Moby *punishment;                /* 0x14 */
} WaveParams;

typedef struct ControllerState {
    int unk_00;
    struct Moby *wave;                      /* 0x04 */
    int enemyCount;                         /* 0x08 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    WaveParams *params;                     /* 0x54 */
    ControllerState *state;                 /* 0x58 */
} Moby;

extern Moby *pA4Controller_pMoby;

extern int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern void Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby(Moby *wave);

void Arena4_StartPunishMent__FUi(unsigned int start)
{
    if (start) {
        Moby *controller = pA4Controller_pMoby;
        ControllerState *state = controller->state;
        Moby *wave = state->wave;

        if (wave != 0) {
            Moby *punishment = wave->params->punishment;

            if (controller->mode == 5 && punishment != 0 && wave != punishment) {
                controller->mode = 4;
                punishment->params->unk_04 = wave->params->unk_04;
                punishment->params->unk_10 = wave->params->unk_10;
                ArenaWave_GetEnemyWaveCount__FP4Moby(punishment);
                state->enemyCount = ArenaWave_GetEnemyWaveCount__FP4Moby(punishment);
                state->wave = punishment;
                Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby(punishment);
            }
        }
    }
}
