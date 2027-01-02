/* BOLTACTOR_EmitRandom__F16BOLTACTOR_FormIDPC7MATRIX4 -- 860 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws a bolt of the given form out of a matrix, upwards with a random
 * sideways velocity and a random tumble. If no actor could be allocated, the
 * form's bolt value is granted to the player directly.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 fwd;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct BOLTACTOR_Actor {
    char pad_00[0x16];
    short form;                 /* 0x16 */
    VEC3 up;                    /* 0x18 */
    VEC3 left;                  /* 0x24 */
    VEC3 forward;               /* 0x30 */
    VEC3 pos;                   /* 0x3C */
    float distance;             /* 0x48 */
    unsigned char magnet;       /* 0x4C */
    char pad_4D[3];
    void *parent;               /* 0x50 */
} BOLTACTOR_Actor;

typedef struct FormInfo {
    int model;                  /* 0x00 */
    int bolts;                  /* 0x04 */
    char pad_08[0x24];
} FormInfo;

extern char D_L01_003AAD9C[];
extern FormInfo D_L01_002AAAA8[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern BOLTACTOR_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, char *troupe, int n);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void PLAYER_GrantBolts__Fi(int n);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(BOLTACTOR_Actor *a, void *def);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);
extern void BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(BOLTACTOR_Actor *self, const VEC3 *velocity, const VEC3 *axis, float s, float c);

#define PER_FRAME (1.0f / 50.0f)
#define RAND_SCALE (1.0f / 2147483648.0f)

static __inline__ float RandRange(float r, float lo, float hi)
{
    return r * RAND_SCALE * (hi - lo) + lo;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Picks a random direction from two random numbers. */
static __inline__ void RandomDirection(VEC3 *out, float a, float b)
{
    MU_RandSeedDirectionVec3__FP4VEC3ff(out, a, b);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

/* Bolts a form is worth: four times as many in replay mode. */
static __inline__ int FormBolts(const FormInfo *info)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? info->bolts * 4 : info->bolts;
}

void BOLTACTOR_EmitRandom__F16BOLTACTOR_FormIDPC7MATRIX4(int form, const MATRIX4 *mtx)
{
    VEC3 local;
    VEC3 velocity;
    VEC3 axis;
    int ok;
    BOLTACTOR_Actor *a;

    a = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, D_L01_003AAD9C, 1);
    if (ok == 0) {
        PLAYER_GrantBolts__Fi(FormBolts(&D_L01_002AAAA8[form]));
    } else {
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(a, *(void **)(D_L01_003AAD9C + D_L01_002AAAA8[form].model * 4 - 0xC));
        a->form = form;
        a->distance = 0.0f;
        a->parent = 0;
        a->magnet = 0;
        {
            float x = rand();
            float y = rand();
            float z = rand();

            SetVec3(&local, x * (8.04f * PER_FRAME * RAND_SCALE) + -4.02f * PER_FRAME,
                y * ((9.0f * PER_FRAME - 6.0f * PER_FRAME) * RAND_SCALE) + 6.0f * PER_FRAME,
                z * (8.04f * PER_FRAME * RAND_SCALE) + -4.02f * PER_FRAME);
        }
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&velocity, mtx, &local);
        Normalize(&a->forward, &velocity);
        {
            float spinMin = 3.0f * PER_FRAME;
            float spinMax = 7.5f * PER_FRAME;
            float r0, r1, r2;
            float angle, s, c;

            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&a->up, &a->left, &a->forward);
            a->pos.x = mtx->pos.x + velocity.x * 0.15f;
            a->pos.y = mtx->pos.y + velocity.y * 0.5f;
            a->pos.z = mtx->pos.z + velocity.z * 0.15f;
            r0 = rand();
            r1 = rand();
            r2 = rand();
            RandomDirection(&axis, r0, r1);
            angle = RandRange(r2, spinMin, spinMax);
            c = cosf(angle);
            s = sqrtf(1.0f - c * c);
            if (angle < 0.0f)
                s = -s;
            BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(a, &velocity, &axis, s, c);
        }
    }
}
