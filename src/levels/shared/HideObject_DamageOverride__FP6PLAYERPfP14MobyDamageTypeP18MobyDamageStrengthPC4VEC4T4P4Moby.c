/* HideObject_DamageOverride__FP6PLAYERPfP14MobyDamageTypeP18MobyDamageStrengthPC4VEC4T4P4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends hiding when the player is hurt: gives the camera back to its driver if
 * the hiding object had taken it, then closes the hiding object.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

/* The object the player hides in. */
typedef struct HideObjectHolder {
    Moby *moby;
} HideObjectHolder;

struct PLAYER;
struct VEC4;

extern HideObjectHolder D_L01_0026BB7C;
extern unsigned char g_update_listener_override;
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void HideObject_End__FP4Moby(Moby *moby);

int HideObject_DamageOverride__FP6PLAYERPfP14MobyDamageTypeP18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct PLAYER *player, float *damage, int *type, int *strength, const struct VEC4 *direction,
    const struct VEC4 *impact, Moby *source)
{
    if (D_L01_0026BB7C.moby->mode == 1) {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
        g_update_listener_override = 0;
    }
    HideObject_End__FP4Moby(D_L01_0026BB7C.moby);
    return -1;
}
