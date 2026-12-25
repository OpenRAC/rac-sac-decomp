/* PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shot of the player's turret with its speed, its damage and its size, plays its sound and
 * lays the first piece of its trail, whose settings are scaled to the size of the shot. Returns the
 * new shot.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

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
    struct Moby *mobies;                    /* 0x20 */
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

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

typedef struct SoundHandle { int data[2]; } SoundHandle;

typedef struct BulletTrailConfig {
    float f00;                              /* 0x00 */
    float headWidth;                        /* 0x04 */
    float tailWidth;                        /* 0x08 */
    float f0C;                              /* 0x0C */
    float f10;                              /* 0x10 */
    float f14;                              /* 0x14 */
    float glowSize;                         /* 0x18 */
    float length;                           /* 0x1C */
    int f20[6];                             /* 0x20 */
} BulletTrailConfig;

typedef struct BulletTrailEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    VEC3 startDirection;                    /* 0x18 */
    VEC3 endDirection;                      /* 0x24 */
    const BulletTrailConfig *config;        /* 0x30 */
} BulletTrailEmitter;

typedef struct ShotState {
    Moby *owner;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float damage;                           /* 0x08 */
    float f0C;                              /* 0x0C */
    float size;                             /* 0x10 */
    int sound;                              /* 0x14 */
} ShotState;

extern const SoundHandle D_L14_003DA570;
extern int D_L14_003DD4A0;
extern BulletTrailConfig D_L14_003DD468;
extern BulletTrailConfig D_L14_00295E58;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern void RefreshBulletTrailConfig__FP17BulletTrailConfig(BulletTrailConfig *config);
extern void EmitParticles__FiPC18BulletTrailEmitterP4Mobyiff(int system, const BulletTrailEmitter *emitter, Moby *moby, int count, float time, float step);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

Moby *PlayerTurretShot_Spawn__FP4MobyP7MATRIX4fff(Moby *owner, const MATRIX4 *matrix, float speed, float damage, float size)
{
    Moby *shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x74F4B85A, 0x74F4B85A, matrix, 0);
    Moby *result;

    if (shot != 0) {
        ShotState *state = shot->state;
        BulletTrailEmitter emitter;
        int system;

        state->owner = owner;
        state->size = size;
        state->speed = speed;
        state->damage = damage;
        system = D_L14_003DD4A0;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(shot, &D_L14_003DA570, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        D_L14_003DD468 = D_L14_00295E58;
        D_L14_003DD468.tailWidth *= state->size;
        D_L14_003DD468.headWidth *= state->size;
        D_L14_003DD468.glowSize *= state->size;
        RefreshBulletTrailConfig__FP17BulletTrailConfig(&D_L14_003DD468);
        emitter.config = &D_L14_003DD468;
        Copy3(&emitter.startDirection, LEFT(shot));
        Copy3(&emitter.endDirection, LEFT(shot));
        Copy3(&emitter.start, POS(shot));
        AddScaled(&emitter.start, &emitter.start, LEFT(shot), 0.5f * D_L14_00295E58.length * state->size);
        AddScaled(&emitter.end, &emitter.start, LEFT(shot), speed * 40.0f);
        EmitParticles__FiPC18BulletTrailEmitterP4Mobyiff(system, &emitter, shot, 1, 0.0f, 0.0f);
        result = shot;
    } else {
        result = 0;
    }
    return result;
}
