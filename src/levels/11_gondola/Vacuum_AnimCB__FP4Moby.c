/* Vacuum_AnimCB__FP4Moby -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tracks the nozzle of the vacuum gun, runs and draws its suction vortex, and
 * launches the comet once the firing delay is over.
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

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int id;
} SOUND_ASSET_HANDLE;

typedef struct PLAYER {
    char pad_000[0x38C];            /* 0x000 */
    unsigned char cameraMoving;     /* 0x38C */
} PLAYER;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x6];               /* 0x40 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];              /* 0x47 */
    struct VacuumState *state;      /* 0x58 */
} Moby;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct VortexData {
    char pad_00[0x2F4];
} VortexData;

typedef struct VacuumState {
    PLAYER *player;             /* 0x000 */
    Moby *manager;              /* 0x004 */
    Moby *target;               /* 0x008 */
    float cooldown;             /* 0x00C */
    float fireDelay;            /* 0x010 */
    float suckDelay;            /* 0x014 */
    int fireHelpTimer;          /* 0x018 */
    int suckHelpTimer;          /* 0x01C */
    int holdFrames;             /* 0x020 */
    int mode;                   /* 0x024 */
    Reticle reticle;            /* 0x028 */
    VortexData vortex;          /* 0x050 */
    VEC3 nozzle;                /* 0x344 */
    int sound;                  /* 0x350 */
    unsigned char firing;       /* 0x354 */
    unsigned char startVortex;  /* 0x355 */
} VacuumState;

typedef struct GadgetData {
    char pad_00[0x60];         /* 0x00 */
    unsigned int ammo;          /* 0x60 */
} GadgetData;

typedef struct GadgetDef {
    char pad_00[0x40];         /* 0x00 */
    unsigned int maxAmmo;       /* 0x40 */
} GadgetDef;

extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char priority, int loop);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int interpolate, int local);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(Moby *moby, VortexData *vortex, const VEC3 *pos, const void *config, int flag);
extern void SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(VortexData *vortex, const VEC3 *pos, Moby *target);
extern int SuckCannonManager_GetSuckCount__FP4Moby(Moby *manager);
extern int SuckCannonManager_ManagerIsFull__FP4Moby(Moby *manager);
extern void SuckCannonManager_FireComet__FP4MobyPC4VEC3T1(Moby *manager, const VEC3 *pos, const VEC3 *dir);
extern void Vacuum_SuckUpADude__FP4MobyP4VEC3T1(Moby *self, VEC3 *pos, VEC3 *dir);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

extern const VEC3 D_L11_002C7870;
extern const SOUND_ASSET_HANDLE D_L11_003CAFD0;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Vacuum_AnimCB__FP4Moby(Moby *self)
{
    MATRIX4 bone;
    VEC3 dir;
    VacuumState *state = self->state;
    PLAYER *player = state->player;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &bone, 2, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->nozzle, &bone, &D_L11_002C7870);

    if (self->phase == 1) {
        if (state->startVortex) {
            SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(self, &state->vortex, &state->nozzle, 0, 0);
            state->startVortex = 0;
        }
        if (GADGET_GetData__FUi(20)->ammo < GADGET_GetDataDef__FUi(20)->maxAmmo && !player->cameraMoving) {
            unsigned int count = SuckCannonManager_GetSuckCount__FP4Moby(state->manager) + GADGET_GetData__FUi(20)->ammo;

            if (!SuckCannonManager_ManagerIsFull__FP4Moby(state->manager)
                && count < GADGET_GetDataDef__FUi(20)->maxAmmo && state->suckDelay == 0.0f) {
                Vacuum_SuckUpADude__FP4MobyP4VEC3T1(self, &state->nozzle, &dir);
            }
        }
        SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(&state->vortex, &state->nozzle, 0);
    }

    if (state->firing && state->fireDelay == 0.0f) {
        if (state->target) {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &dir, 0, 0);
            Subtract(&dir, &dir, &state->nozzle);
            Normalize(&dir);
        } else {
            CopyVector(&dir, (const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(state->player)->row[2]);
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CAFD0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(30, &state->nozzle);
        SuckCannonManager_FireComet__FP4MobyPC4VEC3T1(state->manager, &state->nozzle, &dir);
        state->firing = 0;
    }
}
