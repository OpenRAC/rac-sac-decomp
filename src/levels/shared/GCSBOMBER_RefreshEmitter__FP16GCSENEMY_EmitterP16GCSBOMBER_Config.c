/* GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the bomber's state and motor configs, then the fragment troupes
 * and the three jet effect configs.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101A00.c.
 */

typedef struct FragBlock {
    char pad_00[0x18];
    char *items_18;
    int count_1C;
} FragBlock;

extern void GCSBOMBER_EvadeRefreshConfig__FP26GCSBOMBER_EvadeStateConfig(void *config);
extern void GCSBOMBER_FleeRefreshConfig__FP25GCSBOMBER_FleeStateConfig(void *config);
extern void GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(void *config);
extern void GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(void *config);
extern void GCSENEMY_BankMotorRefreshConfig__FP24GCSENEMY_BankMotorConfig(void *config);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(void *troupe, const void *config);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(void *config);

extern char D_L24_00223FC0[];
extern FragBlock D_L24_003A438C;
extern char D_L24_0025AEB0[];
extern char D_L24_00358F88[];
extern char D_L24_00359128[];
extern char D_L24_003592C8[];

void GCSBOMBER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSBOMBER_Config(void *emitter, char *config)
{
    char *p;
    char *end;
    char *troupeConfig;
    FragBlock *block;

    GCSBOMBER_EvadeRefreshConfig__FP26GCSBOMBER_EvadeStateConfig(config + 0x3C);
    GCSBOMBER_FleeRefreshConfig__FP25GCSBOMBER_FleeStateConfig(config + 0x14);
    GCSENEMY_RecoilMotorRefreshConfig__FP26GCSENEMY_RecoilMotorConfig(config + 0x11C);
    GCSENEMY_KnockMotorRefreshConfig__FP25GCSENEMY_KnockMotorConfig(D_L24_00223FC0);
    GCSENEMY_BankMotorRefreshConfig__FP24GCSENEMY_BankMotorConfig(config + 0x108);

    block = &D_L24_003A438C;
    troupeConfig = D_L24_0025AEB0;
    p = block->items_18;
    end = p + block->count_1C * 0x68;
    if (p != end) {
        do {
            GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, troupeConfig);
            p += 0x68;
        } while (p != end);
    }

    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_00358F88);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_00359128);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_003592C8);
}
