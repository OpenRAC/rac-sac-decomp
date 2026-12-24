/* ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2 -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses a strafe animation code from the object's facing against a
 * direction vector and blends to it when the current animation differs.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1AA218.c.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

extern int ANIM_IsBlending__FP4Moby(char *obj);
extern int MOBY_GetMobyAnim__FPC4Moby(char *obj);
extern float MOBY_GetMobyAnimTime__FPC4Moby(char *obj);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *obj, float f12, int anim, float f13, int a2, int a3);

void ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(char *obj, VEC2 *dir)
{
    int code;
    int cur;
    float dot;
    float dot2;
    float t;

    if (ANIM_IsBlending__FP4Moby(obj) != 0) {
        return;
    }
    dot = *(float *)(obj + 0x20) * dir->x + *(float *)(obj + 0x28) * dir->y;
    if (dot >= 0.70710677f) {
        code = 5;
    } else if (dot <= -0.70710677f) {
        code = 4;
    } else {
        dot2 = *(float *)obj * dir->x + *(float *)(obj + 8) * dir->y;
        if (dot2 > 0.0f) {
            code = 7;
        } else {
            code = 6;
        }
    }
    cur = MOBY_GetMobyAnim__FPC4Moby(obj);
    if (code == cur) {
        return;
    }
    if (cur != 3 && cur != 4 && cur != 6 && cur != 7) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, 0.1f, code, 0.0f, 0, 1);
    } else {
        t = MOBY_GetMobyAnimTime__FPC4Moby(obj);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(obj, 0.1f, code, t, 1, 1);
    }
}
