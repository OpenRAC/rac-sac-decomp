/* PostAnimCallback__16BoltThief_AttackP4Moby -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the two shots of the attack animation, one from each of two bones: aims from
 * the bone at the target, limits the angle to the thief's forward direction and
 * spawns a bullet or, for the other type of thief, a blade slinger shot.
 * The unused w component of the direction is cleared and copied with the vector.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct BoltThiefState {
    char pad_00[0xCC];
    float unk_CC;               /* 0xCC */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    char pad_30[0x10];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct AttackData {
    float strafe[2];            /* 0x00 */
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
    unsigned char shots;        /* 0x10 */
} AttackData;

typedef struct StateMachine {
    char pad_00[0xC];
    AttackData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Attack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_Attack;

extern const VEC3 D_L16_002B76F0;
extern const VEC3 D_L16_002B7700;
extern float D_L16_003B90F8;

extern int BoltThief_AnimIsFiring__FP4Moby(Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone,
                                                            int scaled, int blended);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern float sqrtf(float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC4 *a, const VEC4 *b, int normalized);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);
extern int BoltThiefBullet_Spawn__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *pos, const VEC4 *dir);
extern int BladeSlingerShot_Spawn__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *pos, const VEC4 *dir);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);

static __inline__ void Direction(VEC4 *out, const VEC3 *to, const VEC3 *from)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    out->w = 0.0f;
}

static __inline__ unsigned char Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void PostAnimCallback__16BoltThief_AttackP4Moby(BoltThief_Attack *self, Moby *moby)
{
    AttackData *data = self->machine->data;

    if (BoltThief_AnimIsFiring__FP4Moby(moby) && data->shots < 2) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if ((data->shots == 0 && time >= 1.0f / 30.0f) || time >= 0.5f) {
            BoltThiefState *state = moby->state;
            MATRIX4 bone;
            VEC3 muzzle;
            VEC3 target;
            VEC4 dir;
            VEC4 aim;

            if (data->shots == 0) {
                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 20, 1, 0);
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &bone, &D_L16_002B76F0);
            } else {
                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 14, 1, 0);
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &bone, &D_L16_002B7700);
            }
            ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &target);
            Direction(&dir, &target, &muzzle);
            if (Normalize(&dir)) {
                if (VEC_AngleBetweenVectors__FPC4VEC3T0b(&moby->forward, &dir, 0) > D_L16_003B90F8) {
                    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&aim, &moby->forward, &dir, D_L16_003B90F8);
                } else {
                    Copy(&aim, &dir);
                }
                if (moby->type->forms[moby->form].id == 0x0CAD4AF1) {
                    BoltThiefBullet_Spawn__FP4MobyPC4VEC3T1(moby, &muzzle, &aim);
                    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(30, &muzzle);
                } else {
                    BladeSlingerShot_Spawn__FP4MobyPC4VEC3T1(moby, &muzzle, &aim);
                }
                state->unk_CC = 3.0f;
                data->shots++;
            }
        }
    }
}
