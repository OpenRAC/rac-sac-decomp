/* GuardLaser_Term__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the guard laser's beam unless it has been stopped already.
 */

typedef struct GuardLaserVars {
    char pad_00[0x4];
    char beam[0x134];                   /* 0x04: SecurityLaserBeam */
    unsigned int sound;                 /* 0x138 */
    char pad_13C[0x8];
    unsigned char beamStopped;          /* 0x144 */
} GuardLaserVars;

typedef struct Moby {
    char pad_00[0x58];
    GuardLaserVars *state;              /* 0x58 */
} Moby;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);

void GuardLaser_Term__FP4Moby(Moby *moby)
{
    GuardLaserVars *laser = moby->state;

    if (!laser->beamStopped) {
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(laser->beam);
    }
}
