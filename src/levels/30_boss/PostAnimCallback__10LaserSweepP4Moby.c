/* PostAnimCallback__10LaserSweepP4Moby -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the lasers from two bones during the middle part of the sweep animation,
 * remembers where they came from and plays the laser sound; stops it at the end.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby Moby;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct LaserSweepVars {
    VEC3 pos[2];                            /* 0x00 */
    VEC2 dir[2];                            /* 0x18 */
    int sound;                              /* 0x28 */
    unsigned char firing;                   /* 0x2C */
} LaserSweepVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LaserSweepVars *vars;                   /* 0x0C */
} StateMachine;

typedef struct LaserSweep {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} LaserSweep;

extern int G_invalidSoundHandle;
extern const unsigned int D_L30_00299620[2];    /* bone the lasers leave from */
extern const unsigned int D_L30_00299628[2];    /* bone that gives their direction */
extern const SOUND_ASSET_HANDLE D_L30_0039E4F8;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int a, int b);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void EmitLasers__10LaserSweepPC4VEC3PC4VEC2f(LaserSweep *self, const VEC3 *origin, const VEC2 *dir, float time);

static __inline__ void SetLength(VEC2 *v, float length)
{
    float k = v->x * v->x + v->y * v->y;

    if (!(k < 9.53674316e-07f)) {
        k = length / sqrtf(k);
        v->x = k * v->x;
        v->y = k * v->y;
    }
}

void PostAnimCallback__10LaserSweepP4Moby(LaserSweep *self, Moby *moby)
{
    LaserSweepVars *vars = self->machine->vars;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time > 2.16666675f) {
        MOBY_StopSound__FUi(vars->sound);
        vars->sound = G_invalidSoundHandle;
    } else if (time >= 0.5f) {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            MATRIX4 matrix;
            VEC3 pos;
            VEC2 dir;
            const unsigned int *dirBone = &D_L30_00299628[i];
            const unsigned int *posBone = &D_L30_00299620[i];

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, *posBone, 1, 0);
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, *dirBone, 1, 0);
            if (i != 0) {
                dir.x = matrix.row[1].x;
                dir.y = matrix.row[1].z;
            } else {
                dir.x = -matrix.row[1].x;
                dir.y = -matrix.row[1].z;
            }
            SetLength(&dir, 1.0f);
            EmitLasers__10LaserSweepPC4VEC3PC4VEC2f(self, &pos, &dir, 0.0f);
            vars->pos[i] = pos;
            vars->dir[i] = dir;
        }
        if (!vars->firing) {
            vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039E4F8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        vars->firing = 1;
    }
}
