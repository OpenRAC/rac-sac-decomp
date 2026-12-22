/* SuckCannonCometShared_BounceComet__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a suck cannon comet towards its next target.  The first moby within
 * 10 units that differs from one of the last three it hit becomes the target:
 * the flight direction is aimed at it and the comet enters state 2.  When
 * nothing is in range, the comet turns back, by a random angle of 30 to 60
 * degrees around the vertical axis.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char pad0[0x10];
    Vec3 dir;
    unsigned char pad1C[0x14];
    void *ignored[3];           /* the mobys already hit */
    unsigned char pad3C[0x4];
    unsigned char state;
} CometVars;

typedef struct {
    unsigned char pad0[0x30];
    Vec3 pos;
    unsigned char pad3C[0x1C];
    CometVars *vars;
} CometMoby;

extern float sqrtf(float x);
extern int rand(void);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(void **out, int max, Vec3 *pos, int formFlags, int typeFlags, int ignoreFlags, int category, float range);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(void *moby, Vec3 *out, int predict, int useBone);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(Vec3 *out, Vec3 *in, float angle);

void SuckCannonCometShared_BounceComet__FP4Moby(CometMoby *comet)
{
    void *hits[4];
    Vec3 targetPos;
    CometVars *vars = comet->vars;
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 3, &comet->pos, 0x129, 0x101, 0x22, 1, 10.0f);

    if (count != 0) {
        int i;

        for (i = 0; i < count; i++) {
            unsigned int j;

            for (j = 0; j < 3; j++) {
                if (hits[i] != vars->ignored[j]) {
                    Vec3 *dir = &vars->dir;
                    Vec3 *pos = &comet->pos;
                    float lenSq;

                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(hits[i], &targetPos, 0, 0);
                    vars->dir.x = targetPos.x - comet->pos.x;
                    dir->y = targetPos.y - pos->y;
                    dir->z = targetPos.z - pos->z;
                    lenSq = vars->dir.x * vars->dir.x + dir->y * dir->y + dir->z * dir->z;
                    if (!(lenSq < 9.5367431640625e-07f)) {
                        float inv = 1.0f / sqrtf(lenSq);

                        vars->dir.x *= inv;
                        dir->y *= inv;
                        dir->z *= inv;
                    }
                    vars->state = 2;
                    return;
                }
            }
        }
    } else {
        float angle = (float)rand() * 4.656612873077392578125e-10f * 0.52359879f + 0.52359879f;
        Vec3 *dir = &vars->dir;

        rand();
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(dir, dir, angle);
        vars->dir.x = -vars->dir.x;
        dir->y = -dir->y;
        dir->z = -dir->z;
    }
}
