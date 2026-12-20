/* MAGNABOOTS_Start__FP7RATCHET -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the magna-boots state on the player: clears the boot timers and
 * camera transform flag, blends the attached moby into its boot animation,
 * and copies the default vectors into the player's boot-state block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_054378.c.
 */

extern int g_magna_cam_trans;
extern float G_ZeroVector[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend,
                                               int a2, int a3, float speed);

static __inline__ void Copy4(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void MAGNABOOTS_Start__FP7RATCHET(char *obj) {
    *(int *)(obj + 0xCE0) = 0;
    *(short *)(obj + 0xABA) = 0;
    g_magna_cam_trans = 0;
    *(int *)(obj + 0x3BC) = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(*(void **)(obj + 0x260), 0, 0.125f, 0, 1, 0.0f);
    Copy4((float *)(obj + 0xCC0), (float *)(obj + 0x30));
    *(float *)(obj + 0xCE4) = 0.0f;
    Copy4((float *)(obj + 0xCD0), G_ZeroVector);
}
