/* SecurityLaserController_SetEffectState__FP4Mobyb -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the effects of every laser that this controller owns, by the kind of laser.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x10];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct SecurityLaserControllerParams {
    char pad_00[0x14];
    Moby *lasers[1];            /* 0x14 */
} SecurityLaserControllerParams;

typedef struct SecurityLaserControllerState {
    int numLasers;              /* 0x0 */
} SecurityLaserControllerState;

extern void SecurityLaserStatic_SetEffectState__FP4Mobyb(Moby *self, int on);
extern void SecurityLaserRotating_SetEffectState__FP4Mobyb(Moby *self, int on);
extern void SecurityLaserOmni_SetEffectState__FP4Mobyb(Moby *self, int on);
extern void SecurityLaserSwinging_SetEffectState__FP4Mobyb(Moby *self, int on);

void SecurityLaserController_SetEffectState__FP4Mobyb(Moby *self, int on)
{
    SecurityLaserControllerState *state = self->state;
    SecurityLaserControllerParams *params = self->params;
    int i;

    for (i = 0; i < state->numLasers; i++) {
        Moby *laser = params->lasers[i];

        switch (laser->type->id) {
        case 0x9696221B:
            SecurityLaserStatic_SetEffectState__FP4Mobyb(laser, on);
            break;
        case 0x4641F14B:
            SecurityLaserRotating_SetEffectState__FP4Mobyb(laser, on);
            break;
        case 0xBD34CEAE:
            SecurityLaserOmni_SetEffectState__FP4Mobyb(laser, on);
            break;
        case 0xA16E5D99:
            SecurityLaserSwinging_SetEffectState__FP4Mobyb(laser, on);
            break;
        }
    }
}
