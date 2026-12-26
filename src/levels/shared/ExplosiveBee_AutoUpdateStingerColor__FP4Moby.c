/* ExplosiveBee_AutoUpdateStingerColor__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the colour of the ribbon of a bee sting from the state of the bee, its kind and
 * whether its swarm is poisonous.
 */

typedef struct Moby Moby;
typedef struct RIBBON_LinearSettings RIBBON_LinearSettings;
struct RIBBON_LinearSettings { int words[10]; };

typedef struct BeeVars {
    char pad0[0x3C];
    Moby *swarm;
    char pad40[0x70];
    int kind;
} BeeVars;

struct Moby {
    char pad0[0x45];
    unsigned char state;
    char pad46[0x12];
    BeeVars *vars;
};

extern RIBBON_LinearSettings D_L03_002956E8;
extern RIBBON_LinearSettings D_L03_00295760;
extern RIBBON_LinearSettings D_L03_00295738;
extern RIBBON_LinearSettings D_L03_002956C0;
extern RIBBON_LinearSettings D_L03_00295698;
extern RIBBON_LinearSettings D_L03_00295648;
extern RIBBON_LinearSettings D_L03_00295710;
extern RIBBON_LinearSettings D_L03_00295670;
extern RIBBON_LinearSettings D_L03_00295620;
extern RIBBON_LinearSettings D_L03_002955F8;
extern int SwarmManager_IsPoisonous__FP4Moby(Moby *swarm);
extern void ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(Moby *moby, RIBBON_LinearSettings *settings, RIBBON_LinearSettings *second);

void ExplosiveBee_AutoUpdateStingerColor__FP4Moby(Moby *moby)
{
    BeeVars *vars = moby->vars;

    switch (moby->state) {
    case 9:
    case 10:
    case 11:
        if (vars->kind == 3)
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_002956E8, 0);
        else if (vars->kind == 2)
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295760, &D_L03_00295738);
        else if (SwarmManager_IsPoisonous__FP4Moby(vars->swarm))
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_002956C0, 0);
        else
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295698, 0);
        break;
    case 5:
    case 6:
        ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295648, 0);
        break;
    case 7:
    case 8:
        ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_002956E8, 0);
        break;
    default:
        if (vars->kind == 3)
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295710, 0);
        else if (vars->kind == 2)
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295760, &D_L03_00295738);
        else if (vars->kind == 1)
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295670, 0);
        else if (SwarmManager_IsPoisonous__FP4Moby(vars->swarm))
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_00295620, 0);
        else
            ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(moby, &D_L03_002955F8, 0);
        break;
    }
}
