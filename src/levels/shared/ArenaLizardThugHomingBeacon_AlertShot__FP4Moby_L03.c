/* ArenaLizardThugHomingBeacon_AlertShot__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a flash at the beacon, adds 0.03 to its remaining time and plays a sound.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct BeaconFlashConfig;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x34];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BeaconFlash {
    float life;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const struct BeaconFlashConfig *config;     /* 0x10 */
} BeaconFlash;

extern int D_L03_00294BC4;
extern const struct BeaconFlashConfig D_L03_00294C10;
extern SOUND_ASSET_HANDLE D_L03_003D6608;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                  float volume, float pitch, int b,
                                                                  float distance, unsigned char c, int d);

static __inline__ void EmitFlash(int system, const VEC3 *pos, const struct BeaconFlashConfig *config)
{
    int count;
    BeaconFlash *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        flash->life = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

void ArenaLizardThugHomingBeacon_AlertShot__FP4Moby(Moby *self)
{
    EmitFlash(D_L03_00294BC4, &self->pos, &D_L03_00294C10);
    self->timer += 0.03f;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D6608, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
