/* ExplodingScubaTank_Update__FP4Mobyf -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the scuba tank up: on the first frame it damages what is near, shakes the
 * camera and plays the sound; on the next one it emits three more explosions
 * placed by the camera's axes, spills its bolts and destroys itself.
 * As in the original code, the camera flag is tested twice when the matrix is
 * chosen.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct AudioEventConfig {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;          /* 0x10 */
    unsigned char field_14;         /* 0x14 */
} AudioEventConfig;

struct SOUND_ASSET_HANDLE;

extern int G_levelId;
extern unsigned char g_cam_HasBeenUpdated;
extern const MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const AudioEventConfig D_L29_002C0250;
extern char D_L29_003C1188[];           /* explosion sound */

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags,
    unsigned int damageAmount, int type, int strength, unsigned int extra);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int e, int f);
extern void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *pos, float a, float b, float c, float d, float e);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const void *sound, float volume, float pitch,
                                                               int b, float distance, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void BoltController_SpewBolts__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->y + dir->y * s;
    out->z = a->z + dir->z * s;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC4 *dir, float s)
{
    out->x = a->x - dir->x * s;
    out->y = a->y - dir->y * s;
    out->z = a->z - dir->z * s;
}

void ExplodingScubaTank_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == 1) {
        if (self->phase == 0) {
            GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
                &self->pos, 8.0f,
                ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(1, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                self, 0x129, 0x101, 0xAE3E, 0, 3, 0);
            AudioEvent_Create__FffffPC4VEC3Uib(D_L29_002C0250.field_00, D_L29_002C0250.field_04, D_L29_002C0250.field_08,
                                               D_L29_002C0250.field_0C, &self->pos, D_L29_002C0250.field_10,
                                               D_L29_002C0250.field_14);
            CAMSHAKE_RadialImpulse__FPC4VEC3fffff(&self->pos, 144.0f, 576.0f, 150.0f, 12.0f, 15.0f);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L29_003C1188, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x27, &self->pos);
            self->phase = 1;
        } else {
            const MATRIX4 *camera = GetCameraMatrix() != 0 ? GetCameraMatrix() : &g_identityMatrix;
            VEC3 front;
            VEC3 right;
            VEC3 left;

            SubtractScaled(&front, &self->pos, &camera->row[2], 4.0f);
            AddScaled(&right, &self->pos, &camera->row[0], 3.0f);
            SubtractScaled(&left, &self->pos, &camera->row[0], 3.0f);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x27, &front);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2C, &right);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2C, &left);
            BoltController_SpewBolts__FP4Moby(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
