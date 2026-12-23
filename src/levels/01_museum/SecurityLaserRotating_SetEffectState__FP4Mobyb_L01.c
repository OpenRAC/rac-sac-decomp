/* SecurityLaserRotating_SetEffectState__FP4Mobyb -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the beam of a rotating security laser on or off, and ends its
 * sound when it goes off.
 */

typedef struct LaserConfig {
    char beam[0x28];                /* 0x00 */
    char dustyLaser[0x24];          /* 0x28 */
    char endBurst[4];               /* 0x4C */
} LaserConfig;

typedef struct SecurityLaserRotating {
    const LaserConfig *config;      /* 0x000 */
    char beam[0xF0];                /* 0x004 */
    char pad_F4;
    unsigned char field_F5;         /* 0x0F5 */
    char pad_F6[0x124 - 0xF6];
    unsigned int sound;             /* 0x124 */
} SecurityLaserRotating;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SecurityLaserRotating *data;    /* 0x58 */
} Moby;

extern unsigned int G_invalidSoundHandle;

extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(void *beam, const void *dustyLaser, const void *beamConfig, const void *endBurst);
extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
}

void SecurityLaserRotating_SetEffectState__FP4Mobyb(Moby *self, int on)
{
    SecurityLaserRotating *laser = self->data;

    if (on) {
        if (self->mode == 0) {
            SetMode(self, 1);
            SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(laser->beam, laser->config->dustyLaser, laser->config->beam, laser->config->endBurst);
            laser->field_F5 = 1;
        }
    } else {
        if (self->mode == 1) {
            SetMode(self, 0);
            SecurityLaserBeam_Stop__FP17SecurityLaserBeam(laser->beam);
            if (SOUND_IsHandleValid__FUi(laser->sound)) {
                SOUND_StopPositionalSound__FUib(laser->sound, 0);
                laser->sound = G_invalidSoundHandle;
            }
        }
    }
}
