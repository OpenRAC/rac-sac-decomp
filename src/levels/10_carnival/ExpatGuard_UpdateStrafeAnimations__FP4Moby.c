/* ExpatGuard_UpdateStrafeAnimations__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses a strafe animation code from the guard's facing against its
 * target direction and blends to it when the code changes.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1AA218.c.
 */

extern int ANIM_IsBlending__FP4Moby(char *obj);
extern float MOBY_GetMobyAnimTime__FPC4Moby(char *obj);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *obj, float f12, int anim, float f13, int a2, int a3);

void ExpatGuard_UpdateStrafeAnimations__FP4Moby(char *obj)
{
    char *st;
    int code;
    int cur;
    float dot;
    float dot2;
    float t;

    st = *(char **)(obj + 0x58);
    if (ANIM_IsBlending__FP4Moby(obj) != 0) {
        return;
    }
    dot = *(float *)(obj + 0x20) * *(float *)(st + 0x58) + *(float *)(obj + 0x28) * *(float *)(st + 0x5C);
    if (dot >= 0.70710677f) {
        code = 3;
    } else if (dot <= -0.70710677f) {
        code = 4;
    } else {
        dot2 = *(float *)obj * *(float *)(st + 0x58) + *(float *)(obj + 8) * *(float *)(st + 0x5C);
        if (dot2 > 0.0f) {
            code = 6;
        } else {
            code = 7;
        }
    }
    cur = *(int *)(st + 0x20);
    if (code == cur) {
        return;
    }
    if (cur != 3 && cur != 4 && cur != 6 && cur != 7) {
        *(int *)(st + 0x20) = code;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, 0.1f, code, 0.0f, 0, 1);
    } else {
        t = MOBY_GetMobyAnimTime__FPC4Moby(obj);
        *(int *)(st + 0x20) = code;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, 0.1f, code, t, 1, 1);
    }
}
