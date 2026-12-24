/* EnemyVehicleTorpedo_Detonate__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages everything near the torpedo, plays the explosion and destroys it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TorpedoState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    int spray;                  /* 0x0C */
    char trail[0x20];           /* 0x10 */
    unsigned char homing;       /* 0x30 */
    char pad_31[3];
    VEC3 offset;                /* 0x34 */
    float fallSpeed;            /* 0x40 */
    float scale;                /* 0x44 */
    int unk_48;                 /* 0x48 */
    unsigned int sound;         /* 0x4C */
    unsigned char dodged;       /* 0x50 */
} TorpedoState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    TorpedoState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];

extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

void EnemyVehicleTorpedo_Detonate__FP4Moby(Moby *self)
{
    TorpedoState *state = self->state;

    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&self->pos, 0.2f, 2.0f, self, 0x29, 1, 0xAE3E, 0, 2, 0);
    MOBY_StopSound__FUi(state->sound);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GetSound(g_l06rSoundHandle, 27), &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(4, &self->pos);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
