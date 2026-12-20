/* MAGNABOOTS_HandleCamera__FP6PLAYER -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the camera driver's distance, height, elevation, look-up, basis and
 * drift tether for the magna-boots camera.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_054B90.c.
 */

typedef struct PLAYER PLAYER;

struct PLAYER {
    char pad_000[0x260];
    char *basis_260;            /* 0x260 */
};

extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float f12, int a0, float f13, int a1);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float f12, int a0, float f13, int a1);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float f12, int a0, float f13, int a1);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float f12, int a0, float f13, int a1);
extern void CAMDRIVER_SetBasisUp__FPC4VEC3b(char *vec, int flag);
extern void CAMDRIVER_SetDriftTether__Fff(float f12, float f13);

void MAGNABOOTS_HandleCamera__FP6PLAYER(PLAYER *self)
{
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(5.0f, 10, 1.0f, 0);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10, 1.0f, 0);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(-0.3f, 10, 1.0f, 0);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.2f, 10, 1.0f, 2);
    CAMDRIVER_SetBasisUp__FPC4VEC3b(self->basis_260 + 0x10, 0);
    CAMDRIVER_SetDriftTether__Fff(0.8f, 0.5f);
}
