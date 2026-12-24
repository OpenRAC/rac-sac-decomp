/* GuardLaser_TurnOff__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a guard laser off: stops its sound and beam, marks it as off, and does
 * the same for the laser linked to it.
 */

typedef struct GuardLaserVars {
    char pad_00[0x4];
    char beam[0x134];                   /* 0x04: SecurityLaserBeam */
    unsigned int sound;                 /* 0x138 */
    char pad_13C[0x8];
    unsigned char beamStopped;          /* 0x144 */
} GuardLaserVars;

struct Moby;

typedef struct GuardLaserParams {
    char pad_00[0x20];
    struct Moby *linkedLaser;           /* 0x20 */
} GuardLaserParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0xE];
    GuardLaserParams *params;           /* 0x54 */
    GuardLaserVars *state;              /* 0x58 */
    char pad_5C[0x14];
    int target;                         /* 0x70 */
} Moby;

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);

static __inline__ void StopBeam(Moby *moby)
{
    GuardLaserVars *laser = moby->state;

    laser->beamStopped = 1;
    SecurityLaserBeam_Stop__FP17SecurityLaserBeam(laser->beam);
}

void GuardLaser_TurnOff__FP4Moby(Moby *moby)
{
    GuardLaserParams *params = moby->params;
    GuardLaserVars *laser = moby->state;

    if (moby->mode != 1) {
        SOUND_StopPositionalSound__FUib(laser->sound, 0);
        if (!laser->beamStopped) {
            StopBeam(moby);
        }
        moby->mode = 1;
        moby->target = 0;
        if (params->linkedLaser != 0) {
            GuardLaser_TurnOff__FP4Moby(params->linkedLaser);
        }
    }
}
