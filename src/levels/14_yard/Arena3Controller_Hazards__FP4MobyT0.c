/* Arena3Controller_Hazards__FP4MobyT0 -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the hazards of a wave to the arena: the two sentry turrets, the
 * dodgeball cannons and the floors that flip. Without a wave everything is
 * turned off.
 */

typedef struct Moby Moby;

/* The objects of the arena, linked in the editor. */
typedef struct Arena3ControllerParams {
    Moby *field_00[8];                      /* 0x00 */
    Moby *field_20[8];                      /* 0x20 */
    Moby *field_40[6];                      /* 0x40 */
    Moby *flippyFloors[4];                  /* 0x58 */
    Moby *cannons[2];                       /* 0x68 */
    Moby *firstTurret;                      /* 0x70 */
    Moby *secondTurret;                     /* 0x74 */
    Moby *field_78;                         /* 0x78 */
    Moby *waves[3];                         /* 0x7C */
} Arena3ControllerParams;

/* The hazards that a wave asks for. */
typedef struct Arena3WaveParams {
    unsigned char flipFloors;               /* 0x00 */
    unsigned char useFirstTurret;           /* 0x01 */
    unsigned char useSecondTurret;          /* 0x02 */
    char pad_03[6];
    unsigned char firstProjectileType;      /* 0x09 */
    unsigned char firstFireMode;            /* 0x0A */
    unsigned char secondFireMode;           /* 0x0B */
    char pad_0C;
    unsigned char cannonStock;              /* 0x0D */
    float cannonFireRate;                   /* 0x10 */
} Arena3WaveParams;

struct Moby {
    char pad_00[0x54];
    void *params;                           /* 0x54 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void Arena3SentryTurret_TurnOn__FP4Moby(Moby *turret);
extern void Arena3SentryTurret_TurnOff__FP4Moby(Moby *turret);
extern void Arena3SentryTurret_SetTarget__FP4MobyT0(Moby *turret, Moby *target);
extern void Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(Moby *turret, int projectileType, int fireMode);
extern void Arena3DodgeballCannon_SetStock__FP4MobyUc(Moby *cannon, unsigned char stock);
extern void Arena3DodgeballCannon_SetFireRate__FP4Mobyf(Moby *cannon, float rate);
extern void Arena3FlippyFloor_Flip__FP4Moby(Moby *floor);

#define WAVE_PARAMS(wave) ((Arena3WaveParams *)(wave)->params)

/* The projectile that goes with a fire mode. */
static __inline__ int GetProjectileType(int fireMode)
{
    int type = 0;

    switch (fireMode) {
    case 0:
        return type;
    case 1:
        type = 1;
        break;
    case 2:
        type = 2;
        break;
    }
    return type;
}

void Arena3Controller_Hazards__FP4MobyT0(Moby *self, Moby *wave)
{
    Arena3ControllerParams *params = self->params;
    unsigned int i;

    if (wave == 0) {
        Arena3SentryTurret_TurnOff__FP4Moby(params->firstTurret);
        Arena3SentryTurret_TurnOff__FP4Moby(params->secondTurret);
        for (i = 0; i < 2; i++) {
            Arena3DodgeballCannon_SetStock__FP4MobyUc(params->cannons[i], 0);
        }
    } else {
        unsigned char stock;
        float rate;

        if (WAVE_PARAMS(wave)->useFirstTurret) {
            Arena3SentryTurret_TurnOn__FP4Moby(params->firstTurret);
            Arena3SentryTurret_SetTarget__FP4MobyT0(params->firstTurret, g_pActivePlayer->moby);
            Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(params->firstTurret, WAVE_PARAMS(wave)->firstProjectileType, WAVE_PARAMS(wave)->firstFireMode);
        } else {
            Arena3SentryTurret_TurnOff__FP4Moby(params->firstTurret);
        }
        if (WAVE_PARAMS(wave)->useSecondTurret) {
            int fireMode;

            Arena3SentryTurret_TurnOn__FP4Moby(params->secondTurret);
            Arena3SentryTurret_SetTarget__FP4MobyT0(params->secondTurret, g_pActivePlayer->moby);
            fireMode = WAVE_PARAMS(wave)->secondFireMode;
            Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(params->secondTurret, GetProjectileType(fireMode), fireMode);
        } else {
            Arena3SentryTurret_TurnOff__FP4Moby(params->secondTurret);
        }
        rate = WAVE_PARAMS(wave)->cannonFireRate;
        stock = WAVE_PARAMS(wave)->cannonStock;
        for (i = 0; i < 2; i++) {
            Arena3DodgeballCannon_SetFireRate__FP4Mobyf(params->cannons[i], rate);
            Arena3DodgeballCannon_SetStock__FP4MobyUc(params->cannons[i], stock);
        }
        if (WAVE_PARAMS(wave)->flipFloors) {
            for (i = 0; i < 4; i++) {
                Arena3FlippyFloor_Flip__FP4Moby(params->flippyFloors[i]);
            }
        }
    }
}
