/* PostAnimCallback__10BombLaunchP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches the next jack bomb once the launch animation reaches the time of the
 * current shot: it leaves from one of two bones, alternately, against the
 * direction of the bone.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct JackData {
    char pad_000[0x120];
    int anim;                       /* 0x120 */
} JackData;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    JackData *data;                 /* 0x58 */
} Moby;

typedef struct BombLaunch BombLaunch;

extern float D_L11_002C5D60[2];
extern unsigned int D_L11_002C5D68[2];
extern int D_L11_00284EBC;
extern float g_FudgeOffFloor;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *m, unsigned int bone, int flag, int t);
extern void JackBomb_Launch__FPC4VEC3T0(const VEC3 *pos, const VEC3 *dir);
extern float sqrtf(float x);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

void PostAnimCallback__10BombLaunchP4Moby(BombLaunch *self, Moby *moby)
{
    JackData *data = moby->data;

    if (data->anim == 0x11) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            moby->phase = 0;
        if (moby->phase < 2) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= D_L11_002C5D60[moby->phase]) {
                MATRIX4 m;
                VEC3 dir;
                float len;

                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &m, D_L11_002C5D68[D_L11_00284EBC++ & 1], 1, 1);
                m.row[3].y += g_FudgeOffFloor;
                len = Length(&m.row[0]);
                Scale(&dir, &m.row[0], -1.0f / len);
                JackBomb_Launch__FPC4VEC3T0((const VEC3 *)&m.row[3], &dir);
                moby->phase++;
            }
        }
    }
}
