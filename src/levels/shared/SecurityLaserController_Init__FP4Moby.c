/* SecurityLaserController_Init__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the laser settings of the current difficulty and mode to every laser the
 * controller owns, by the kind of the laser.
 */

typedef struct SecurityLaserParams {
    unsigned char visible;          /* 0x00 */
    unsigned char armed;            /* 0x01 */
    char pad_02[0x62];
} SecurityLaserParams;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SecurityLaserControllerParams {
    int field_00;                   /* 0x00 */
    char pad_04[0x10];
    Moby *lasers[13];               /* 0x14 */
    unsigned char setting;          /* 0x48 */
} SecurityLaserControllerParams;

typedef struct SecurityLaserControllerState {
    int count;                      /* 0x00 */
} SecurityLaserControllerState;

extern SecurityLaserParams D_L01_002AD9F0[][2];

extern void SecurityLaserStatic_SetParams__FP4MobyPC19SecurityLaserParams(
    Moby *laser, const SecurityLaserParams *params);
extern void SecurityLaserRotating_SetParams__FP4MobyPC19SecurityLaserParams(
    Moby *laser, const SecurityLaserParams *params);
extern void SecurityLaserOmni_SetParams__FP4MobyPC19SecurityLaserParams(
    Moby *laser, const SecurityLaserParams *params);
extern void SecurityLaserSwinging_SetParams__FP4MobyPC19SecurityLaserParams(
    Moby *laser, const SecurityLaserParams *params);

int SecurityLaserController_Init__FP4Moby(Moby *self)
{
    SecurityLaserControllerState *state = self->state;
    SecurityLaserControllerParams *params = self->params;
    const SecurityLaserParams *laserParams;
    int i;

    if (state->count == 0)
        return 0;
    if (params->field_00 == 0)
        return 0;
    laserParams = &D_L01_002AD9F0[params->setting][self->mode];
    for (i = 0; i < state->count; i++) {
        params->lasers[i]->flags |= 0x10;
        switch (params->lasers[i]->type->id) {
        case 0x9696221B:
            SecurityLaserStatic_SetParams__FP4MobyPC19SecurityLaserParams(params->lasers[i],
                                                                          laserParams);
            break;
        case 0x4641F14B:
            SecurityLaserRotating_SetParams__FP4MobyPC19SecurityLaserParams(params->lasers[i],
                                                                            laserParams);
            break;
        case 0xBD34CEAE:
            SecurityLaserOmni_SetParams__FP4MobyPC19SecurityLaserParams(params->lasers[i],
                                                                        laserParams);
            break;
        case 0xA16E5D99:
            SecurityLaserSwinging_SetParams__FP4MobyPC19SecurityLaserParams(params->lasers[i],
                                                                            laserParams);
            break;
        }
    }
    self->phase = 0;
    return 1;
}
