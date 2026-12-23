/* GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts or stops the wild firing of a turret; only two turret types can do it.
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

void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, int enable)
{
    unsigned char spaz;

    if (!turret->unk_2C) {
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(turret);
        return;
    }
    spaz = enable && (config->type == 4 || config->type == 5);
    if (!turret->spaz)
        turret->unk_20 = 0.0f;
    turret->spaz = spaz;
    if (!spaz) {
        turret->unk_24 = 0.0f;
        turret->unk_28 = 0.0f;
    }
}
