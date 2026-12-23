/* BoltThief_UpdateStrafeAnimations__FP4MobyP4VEC2b -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the strafe animation that fits the direction of movement, in its firing
 * variant when asked for or while a shot is still playing, and blends to it.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float unk_3C;                           /* 0x3C */
} Moby;

extern int ANIM_IsBlending__FP4Moby(Moby *moby);
extern int BoltThief_AnimIsFiring__FP4Moby(Moby *moby);
extern int BoltThief_AnimIsStrafing__FP4Moby(Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ float DotXZ(const VEC4 *axis, const VEC2 *dir)
{
    return axis->x * dir->x + axis->z * dir->z;
}

void BoltThief_UpdateStrafeAnimations__FP4MobyP4VEC2b(Moby *moby, VEC2 *dir, int fire)
{
    if (!ANIM_IsBlending__FP4Moby(moby)) {
        unsigned int current = MOBY_GetMobyAnim__FPC4Moby(moby);
        int firing = 0;
        unsigned int anim;
        float along;

        if (fire || (BoltThief_AnimIsFiring__FP4Moby(moby) && !MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))) {
            firing = 1;
        }
        along = DotXZ(&moby->forward, dir);
        if (along >= 0.70710677f) {
            anim = firing ? 15 : 11;
        } else if (along <= -0.70710677f) {
            anim = firing ? 14 : 10;
        } else if (DotXZ(&moby->right, dir) < 0.0f) {
            anim = firing ? 17 : 13;
        } else {
            anim = firing ? 16 : 12;
        }
        if (anim != current) {
            if (BoltThief_AnimIsStrafing__FP4Moby(moby) && anim >= 10 && anim < 14) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 1, 1, MOBY_GetMobyAnimTime__FPC4Moby(moby));
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.1f, 0, 1, 0.0f);
            }
        }
    }
}
