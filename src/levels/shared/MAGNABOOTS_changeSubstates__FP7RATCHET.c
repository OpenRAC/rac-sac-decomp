/* MAGNABOOTS_changeSubstates__FP7RATCHET -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the requested substate: starts its animation and sound and sets up the
 * jump velocity or the first person view.
 */

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct Animation {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} Animation;

typedef struct Moby {
    char pad_00[0x48];
    Animation *anim;                        /* 0x48 */
} Moby;

typedef struct RATCHET {
    VEC4 right;                             /* 0x000 */
    VEC4 up;                                /* 0x010 */
    VEC4 forward;                           /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_040[0x6C];
    float velocity[4];                      /* 0x0AC */
    char pad_0BC[0x130];
    float gravity[4];                       /* 0x1EC */
    float groundNormal[4];                  /* 0x1FC */
    char pad_20C[0x54];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xE0];
    int unk_344;                            /* 0x344 */
    char pad_348[0x29];
    unsigned char hasWeapon;                /* 0x371 */
    char pad_372[0x01];
    unsigned char unk_373;                  /* 0x373 */
    char pad_374[0x40];
    Moby *weapon;                           /* 0x3B4 */
    char pad_3B8[0x04];
    int animation;                          /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short state;                   /* 0xAB6 */
    char pad_AB8[0x02];
    unsigned short substate;                /* 0xABA */
    char pad_ABC[0x24];
    int unk_AE0;                            /* 0xAE0 */
    char pad_AE4[0x24];
    int airborne;                           /* 0xB08 */
    char pad_B0C[0x1C4];
    float jumpVelocity[4];                  /* 0xCD0 */
    unsigned int nextSubstate;              /* 0xCE0 */
} RATCHET;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct SoundRef {
    void *sound;
} SoundRef;

extern const float G_ZeroVector[4];
extern SoundRef G_pPlayerJumpSound;
extern SoundRef G_pPlayerLandSound;
extern float g_plr_coll_sphr_rad;
extern float g_plr_coll_sphr_y_ofs;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float start);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(Moby *moby, void *sound, void *a, int b, int c, void *d, int e, void *f);
extern void WrenchShared_PlaySwingSound__FP4Moby(Moby *wrench);
extern void CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3(MATRIX3 *basis);
extern void FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(RATCHET *player, const MATRIX3 *basis, float radius, float offset);

static __inline__ void Copy4(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

static __inline__ void Scale3(float *out, const float *in, float scale)
{
    out[0] = scale * in[0];
    out[1] = scale * in[1];
    out[2] = scale * in[2];
}

/* Removes the part of a vector that lies along an axis. */
static __inline__ void RemoveAlong(float *v, const float *axis)
{
    float along = v[0] * axis[0] + v[1] * axis[1] + v[2] * axis[2];

    v[0] = v[0] - axis[0] * along;
    v[1] = v[1] - axis[1] * along;
    v[2] = v[2] - axis[2] * along;
}

static __inline__ void PlayAnimation(RATCHET *self, int anim, float blend, float start)
{
    self->animation = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, anim, blend, 0, 1, start);
}

void MAGNABOOTS_changeSubstates__FP7RATCHET(RATCHET *self)
{
    if (self->substate != self->nextSubstate) {
        switch (self->nextSubstate) {
        case 0:
            break;
        case 1:
            PlayAnimation(self, 0x29, 0.125f, 0.0f);
            break;
        case 5:
            WrenchShared_PlaySwingSound__FP4Moby(self->weapon);
            PlayAnimation(self, 0xC, 0.1f, 0.4f);
            self->moby->anim->speed = 1.6f;
            if (self->weapon != 0) MOBY_SnapMobyAnim__FP4MobyUif(self->weapon, 2, 0.0f);
            break;
        case 6:
            PlayAnimation(self, 0x1A, 0.05f, 0.0f);
            break;
        case 2:
            MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, G_pPlayerJumpSound.sound, 0, 0, 0, 0, 0, 0);
            self->airborne = 1;
            Scale3(self->jumpVelocity, self->gravity, 0.07f);
            PlayAnimation(self, 4, 0.2f, 0.0f);
            break;
        case 3:
            PlayAnimation(self, 5, 0.2f, 0.0f);
            break;
        case 4:
            Copy4(self->jumpVelocity, G_ZeroVector);
            self->airborne = 0;
            MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, G_pPlayerLandSound.sound, 0, 0, 0, 0, 0, 0);
            PlayAnimation(self, 6, 0.1f, 0.0f);
            break;
        case 7:
            PlayAnimation(self, 0x12, 0.15f, 0.0f);
            break;
        case 8:
            self->airborne = 1;
            Scale3(self->jumpVelocity, self->gravity, 0.04f);
            PlayAnimation(self, 0x13, 0.15f, 0.0f);
            break;
        case 9: {
            MATRIX3 basis;

            CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3(&basis);
            FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(self, &basis, g_plr_coll_sphr_rad, g_plr_coll_sphr_y_ofs);
            break;
        }
        case 10:
            PlayAnimation(self, 0x5C, 0.05f, 0.0f);
            RemoveAlong(self->velocity, &self->up.x);
            break;
        }
        self->substate = self->nextSubstate;
    }
}
