/* EnemyCar_PostAnimCallback__FP4Moby -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the charge effect with the gun of the car while it charges, and fires the
 * laser when the charge is over. The result of the sound call is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct EnergyChargeGroup { char data[0x28]; } EnergyChargeGroup;
typedef struct EnergyEmitterConfig EnergyEmitterConfig;
typedef struct EffectCallbackManager { int data; } EffectCallbackManager;

typedef struct EnemyCar {
    char pad_00[0xF8];
    int burst;                              /* 0xF8 */
    EnergyChargeGroup charge;               /* 0xFC */
    char pad_124[8];
    EffectCallbackManager effects;          /* 0x12C */
} EnemyCar;

typedef struct Moby {
    MATRIX4 mat;                            /* 0x00 */
    char pad_40[6];
    unsigned char fireState;                /* 0x46 */
    char pad_47[0x11];
    EnemyCar *state;                        /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern const VEC3 D_L26_002372B8;
extern const EnergyEmitterConfig D_L26_00237338;
extern SoundHandle g_l09rSoundHandle[];
extern float sqrtf(float x);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float charge, const VEC3 *pos);
extern Moby *EnemyCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *self, VEC3 *pos, VEC3 *dir);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(const VEC3 *pos, const VEC3 *dir, Moby *owner, Moby *target);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

static __inline__ float NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float scale = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, inverse;

    if (scale < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(scale);
    inverse = 1.0f / length;
    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
    return length;
}

/* Position of the muzzle of the gun in the world. */
static __inline__ void GetMuzzlePos(const Moby *self, VEC3 *pos)
{
    MATRIX4 bone;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &bone, 6);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &bone, &D_L26_002372B8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &self->mat, pos);
}

/* Position and direction of the muzzle of the gun in the world. */
static __inline__ void GetMuzzle(const Moby *self, VEC3 *pos, VEC3 *dir)
{
    MATRIX4 bone;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &bone, 6);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &bone, &D_L26_002372B8);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &self->mat, pos);
    NormalizeOr(dir, &bone.left, &self->mat.at);
}

void EnemyCar_PostAnimCallback__FP4Moby(Moby *self)
{
    EnemyCar *car = self->state;
    VEC3 pos;

    if (self->fireState == 2) {
        GetMuzzlePos(self, &pos);
        EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&car->charge, &D_L26_00237338, self->timer / 12.0f, &pos);
    } else if (self->fireState == 3) {
        if (self->timer <= 1.0f / 25.0f) {
            {
                Moby *target;

                {
                    VEC3 dir;

                    GetMuzzle(self, &pos, &dir);
                    target = EnemyCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1(self, &pos, &dir);
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, Sound(11), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(&pos, &dir, self, target);
                }
                if (car->burst == 3) {
                    PAR_DestroyGroup__FP9PAR_Group(&car->charge);
                }
            }
            self->fireState = 4;
        } else if (car->burst == 3) {
            GetMuzzlePos(self, &pos);
            EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&car->charge, &D_L26_00237338, 1.0f, &pos);
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&car->effects, self);
}
