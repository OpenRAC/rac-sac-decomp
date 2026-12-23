/* GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates every turret whose bit is set in the mask and deactivates the
 * others.
 */

typedef struct {
    char pad_00[0x30];
} GCSENEMY_Turret;              /* size 0x30 */

typedef struct {
    char pad_00[0xC];
} GCSENEMY_TurretConfig;        /* size 0xC */

typedef struct {
    char pad_00[0x60];
    GCSENEMY_TurretConfig turrets[8];   /* 0x60 */
} GCSCORVETTE_Config;

typedef struct {
    char pad_00[0x278];
    GCSENEMY_Turret turrets[8];         /* 0x278 */
    char pad_3F8[0x430 - 0x3F8];
    const GCSCORVETTE_Config *config;   /* 0x430 */
} GCSCORVETTE_Actor;

extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, float delay, float duration);
extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(GCSENEMY_Turret *turret);

void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(GCSCORVETTE_Actor *self, int mask, float delay, float duration)
{
    GCSENEMY_Turret *turrets = self->turrets;
    int i;

    for (i = 0; i < 8; i++) {
        if ((mask >> i) & 1) {
            GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(&self->turrets[i], &self->config->turrets[i], delay, duration);
        } else {
            GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&turrets[i]);
        }
    }
}
