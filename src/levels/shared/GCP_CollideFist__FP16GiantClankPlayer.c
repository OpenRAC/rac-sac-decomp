/* GCP_CollideFist__FP16GiantClankPlayer -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * During the striking part of a melee animation, tests a sphere around giant Clank's fist against
 * the world and hits the moby it touches when that one can take damage.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    void *damage;                           /* 0x20: the function that takes a hit, or 0 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float f0C;                              /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, VEC3 *contact, VEC3 *push, VEC3 *delta, float *distance, CollSurfaceInfo *surface,
    const VEC3 *pos, float radius, int a, int b, int c, unsigned int mask, int flag);

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, u32 bone, int a, int b);

typedef struct MeleeAttack {
    int anim;                               /* 0x00 */
    char pad_04[0xC];
    float start;                            /* 0x10 */
    float end;                              /* 0x14 */
    int f18;                                /* 0x18 */
    u32 bone;                               /* 0x1C */
    float radius;                           /* 0x20 */
    char pad_24[8];
    u32 attack;                             /* 0x2C */
    int sound;                              /* 0x30 */
} MeleeAttack;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xAE8 - 0x264];
    float height;                           /* 0xAE8 */
    char pad_AEC[0xBBC - 0xAEC];
    int anim;                               /* 0xBBC */
} GiantClankPlayer;

extern int G_levelId;
extern const MeleeAttack D_L05_00238238[3];
extern float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(u32 enemy, u32 attack, u32 level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(u32 enemy, u32 attack, u32 level, int replay);
extern void GCP_HitMoby__FP16GiantClankPlayerP4Mobyf18MobyDamageStrengthP4VEC313GCPMeleeSound(GiantClankPlayer *self, Moby *target, float damage, int strength, VEC3 *pos, int sound);

static __inline__ float GetDamage(u32 enemy, u32 attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetStrength(u32 enemy, u32 attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void GCP_CollideFist__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    float time = GCP_AnimGetTime__FP16GiantClankPlayer(self);
    int anim = self->anim;
    int i;

    for (i = 0; i < 3; i++) {
        const MeleeAttack *attack = &D_L05_00238238[i];

        if (anim == attack->anim) {
            VEC3 pos;
            VEC3 out;
            VEC3 contact;
            VEC3 push;
            VEC3 delta;
            CollSurfaceInfo surface;
            float distance;
            float radius;

            if (time < attack->start || time > attack->end)
                return;
            radius = self->height * attack->radius;
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self->moby, &pos, attack->bone, 1, 0);
            if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
                    &out, &contact, &push, &delta, &distance, &surface, &pos, radius, 0x68, 0, 0, 0, 1)) {
                float damage = GetDamage(0x86E8A1BF, attack->attack);
                int strength = GetStrength(0x86E8A1BF, attack->attack);

                if (surface.type == 2 && surface.moby != self->moby && surface.moby->type->damage != 0)
                    GCP_HitMoby__FP16GiantClankPlayerP4Mobyf18MobyDamageStrengthP4VEC313GCPMeleeSound(self, surface.moby, damage, strength, &contact, attack->sound);
            }
            return;
        }
    }
}
