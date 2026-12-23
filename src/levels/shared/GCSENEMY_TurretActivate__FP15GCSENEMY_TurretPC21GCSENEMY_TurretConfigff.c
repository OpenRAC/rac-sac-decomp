/* GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the two firing times of a turret from its configuration, or deactivates it
 * when it cannot fire.
 */

typedef struct GCSENEMY_Turret {
    char pad_00[0x18];
    float unk_18;               /* 0x18 */
    float unk_1C;               /* 0x1C */
    float unk_20;               /* 0x20 */
    float unk_24;               /* 0x24 */
    float unk_28;               /* 0x28 */
    unsigned char unk_2C;       /* 0x2C */
    unsigned char spaz;         /* 0x2D */
} GCSENEMY_Turret;

typedef struct GCSENEMY_TurretConfig {
    unsigned int type;          /* 0x00 */
    float unk_04;               /* 0x04 */
    float unk_08;               /* 0x08 */
} GCSENEMY_TurretConfig;

extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(GCSENEMY_Turret *turret);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, float extraTime, float delayScale)
{
    float coefficient;

    if (!turret->unk_2C) {
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(turret);
        return;
    }
    coefficient = MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    turret->unk_18 = config->unk_04 + extraTime;
    turret->unk_1C = config->unk_08 * delayScale * coefficient;
}
