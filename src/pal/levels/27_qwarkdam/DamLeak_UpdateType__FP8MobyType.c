/* DamLeak_UpdateType__FP8MobyType -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Saves the state of the leaks when the checkpoint changes and shows their
 * total health in the boss bar.
 */

typedef struct {
    char pad_00[8];
    float unk_08; /* 0x08 */
    float unk_0C; /* 0x0C */
    float unk_10; /* 0x10 */
} State;

typedef struct {
    char pad_00[0x58];
    State *state; /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x3C];
    unsigned int numMobys; /* 0x3C */
} MobyType;

typedef struct {
    float unk_00; /* 0x00 */
    float unk_04; /* 0x04 */
    float unk_08; /* 0x08 */
    Moby *moby;   /* 0x0C */
} SavedLeak;

typedef struct {
    char pad_0000[0xF754];
    unsigned char unk_F754; /* 0xF754 */
    unsigned char unk_F755; /* 0xF755 */
} GlobalVars;

extern GlobalVars *pGV;
extern int G_levelId;
extern int D_L27_0020B91C;
extern float D_L27_0020B924;
extern SavedLeak D_L27_00342408[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);

void DamLeak_UpdateType__FP8MobyType(MobyType *type)
{
    float health;
    float otherHealth;
    unsigned int i;

    if (pGV->unk_F755 && pGV->unk_F754 != D_L27_0020B91C) {
        for (i = 0; i < 6; i++) {
            if (D_L27_00342408[i].moby != 0) {
                State *state = D_L27_00342408[i].moby->state;

                D_L27_00342408[i].unk_04 = state->unk_0C;
                D_L27_00342408[i].unk_00 = state->unk_08;
                D_L27_00342408[i].unk_08 = state->unk_10;
            }
        }
        D_L27_0020B91C = pGV->unk_F754;
    }
    health = ENEMYSTATS_GetHealth__FUiUib(0x40CECE24, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    otherHealth = ENEMYSTATS_GetHealth__FUiUib(0xDF5F3EBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    HUDBOSSBAR_Refresh__FUiffUc(0x7B5, type->numMobys * health + type->numMobys * otherHealth, D_L27_0020B924, 0x4B);
}
