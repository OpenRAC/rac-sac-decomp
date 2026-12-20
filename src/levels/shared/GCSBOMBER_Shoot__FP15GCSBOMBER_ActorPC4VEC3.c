/* GCSBOMBER_Shoot__FP15GCSBOMBER_ActorPC4VEC3 -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the bomber's shot: a randomly jittered direction through the actor's
 * basis for the two scatter modes, otherwise the normalised direction to the
 * target point, then fires the shot.
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100910.c.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    int mode;
} Ctl;

typedef struct {
    char pad_00[0xC0];
    float m[12];
    char pad_F0[0x23C - 0xF0];
    Ctl *ctl;
} GCSBOMBER_Actor;

extern float D_L24_0025AEA0[];
extern int rand(void);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, float *m, float *v);
extern void MU_RandSeedDirectionVec3__FP4VEC3ffff(VEC3 *out, float a, float b, float c, float d);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, float *m, VEC3 *v);
extern void GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(int gun, VEC3 *p, VEC3 *dir);

static __inline__ unsigned char NormTo(VEC3 *out, VEC3 *in)
{
    float d2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;
    if (d2 < 9.536743e-7f)
        return 0;
    inv = 1.0f / sqrtf(d2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static __inline__ void NormRaw(VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void Scatter(float *m, VEC3 *dir, VEC3 *tmp)
{
    MU_RandSeedDirectionVec3__FP4VEC3ffff(tmp, 0.17f, 0.71f, (float)rand(), (float)rand());
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(dir, m, tmp);
}

void GCSBOMBER_Shoot__FP15GCSBOMBER_ActorPC4VEC3(GCSBOMBER_Actor *o, float *target)
{
    VEC3 p;
    VEC3 dir;
    VEC3 tmp;
    Ctl *c;
    int mode;

    c = o->ctl;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&p, o->m, D_L24_0025AEA0);
    mode = c->mode;
    if ((unsigned int)(mode - 4) < 2) {
        Scatter(o->m, &dir, &tmp);
        NormRaw(&dir);
    } else {
        tmp.x = target[0] - p.x;
        tmp.y = target[1] - p.y;
        tmp.z = target[2] - p.z;
        if (!NormTo(&dir, &tmp))
            return;
    }
    GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(mode, &p, &dir);
}
