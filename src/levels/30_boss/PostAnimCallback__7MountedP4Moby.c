/* PostAnimCallback__7MountedP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the animation step, copies sixteen words of the desired matrix
 * supplied by the boss controller into the object, then updates the camera.
 *
 * Adapted from rac5-sm-decomp src/levels/19_multiplayer_04/LEVEL_19_15BB18.c.
 */

typedef struct Mounted Mounted;

typedef struct Desc {
    char pad_00[0x38];
    struct Moby *controller_38;
} Desc;

typedef struct Moby {
    float v_00[16];
    char pad_40[0x14];
    Desc *desc_54;
} Moby;

extern float *FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(Moby *controller);
extern void Klunk_UpdateCamera__FP4Moby(Moby *m);

void PostAnimCallback__7MountedP4Moby(Mounted *self, Moby *moby)
{
    float *src;
    float *dst;

    src = FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(moby->desc_54->controller_38);
    dst = moby->v_00;
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
    Klunk_UpdateCamera__FP4Moby(moby);
}
