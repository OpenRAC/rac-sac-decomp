/* Arena5Controller_Hazards__FP4MobyT0 -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the arena's turrets, dodgeball cannons and flipping floors the way a wave
 * asks for, or turns the turrets and cannons off when there is no wave.
 */

typedef struct WaveParams {
    unsigned char flipFloors;       /* 0x00 */
    unsigned char turretOn[2];      /* 0x01 */
    char pad_03[0xA];
    unsigned char cannonStock;      /* 0x0D */
    char pad_0E[2];
    float cannonFireRate;           /* 0x10 */
} WaveParams;

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
} Moby;

typedef struct ControllerParams {
    char pad_00[0x78];
    Moby *floors[4];                /* 0x78 */
    Moby *cannons[2];               /* 0x88 */
    Moby *turrets[2];               /* 0x90 */
} ControllerParams;

extern void Arena3SentryTurret_TurnOff__FP4Moby(Moby *moby);
extern void Arena3SentryTurret_TurnOn__FP4Moby(Moby *moby);
extern void Arena3DodgeballCannon_SetStock__FP4MobyUc(Moby *moby, unsigned char stock);
extern void Arena3DodgeballCannon_SetFireRate__FP4Mobyf(Moby *moby, float rate);
extern void Arena3FlippyFloor_Flip__FP4Moby(Moby *moby);

void Arena5Controller_Hazards__FP4MobyT0(Moby *self, Moby *wave)
{
    ControllerParams *params = self->params;

    if (wave == 0) {
        unsigned int i;

        Arena3SentryTurret_TurnOff__FP4Moby(params->turrets[0]);
        Arena3SentryTurret_TurnOff__FP4Moby(params->turrets[1]);
        for (i = 0; i < 2; i++)
            Arena3DodgeballCannon_SetStock__FP4MobyUc(params->cannons[i], 0);
    } else {
        float fireRate;
        unsigned char stock;
        unsigned int i;

        if (((WaveParams *)wave->params)->turretOn[0])
            Arena3SentryTurret_TurnOn__FP4Moby(params->turrets[0]);
        else
            Arena3SentryTurret_TurnOff__FP4Moby(params->turrets[0]);
        if (((WaveParams *)wave->params)->turretOn[1])
            Arena3SentryTurret_TurnOn__FP4Moby(params->turrets[1]);
        else
            Arena3SentryTurret_TurnOff__FP4Moby(params->turrets[1]);
        fireRate = ((WaveParams *)wave->params)->cannonFireRate;
        stock = ((WaveParams *)wave->params)->cannonStock;
        for (i = 0; i < 2; i++) {
            Arena3DodgeballCannon_SetFireRate__FP4Mobyf(params->cannons[i], fireRate);
            Arena3DodgeballCannon_SetStock__FP4MobyUc(params->cannons[i], stock);
        }
        if (((WaveParams *)wave->params)->flipFloors) {
            unsigned int j;

            for (j = 0; j < 4; j++)
                Arena3FlippyFloor_Flip__FP4Moby(params->floors[j]);
        }
    }
}
