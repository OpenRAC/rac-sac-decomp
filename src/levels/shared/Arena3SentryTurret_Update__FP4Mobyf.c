/* Arena3SentryTurret_Update__FP4Mobyf -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the current mode of the turret, turns it from its rest pose to its aim, and answers
 * shots of the wrong kind with a sound and, after enough of them, a help message.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct TurretState {
    char pad_00[8];
    MATRIX4 restMatrix;                     /* 0x08 */
    char pad_48[8];
    float yaw;                              /* 0x50 */
    float pitch;                            /* 0x54 */
    char pad_58[0xB8];
    unsigned int blockedShots;              /* 0x110 */
    char pad_114[4];
    unsigned char on;                       /* 0x118 */
    unsigned char activating;               /* 0x119 */
} TurretState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    char pad_44;
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    TurretState *state;                     /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;                      /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GlobalSounds {
    SOUND_ASSET_HANDLE sounds[7];           /* 0x00 */
} GlobalSounds;

extern GlobalSounds g_globalSoundHandle;
extern char D_L14_002CFAA8[];               /* "ht_arena_turretnoshot" */

extern int Arena3SentryTurret_UpdatePowerdown__FP4Mobyf(Moby *self, float dt);
extern int Arena3SentryTurret_UpdatePowerup__FP4Mobyf(Moby *self, float dt);
extern int Arena3SentryTurret_UpdateTargeting__FP4Mobyf(Moby *self, float dt);
extern int Arena3SentryTurret_UpdateFire__FP4Mobyf(Moby *self, float dt);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);
extern Moby *PROJECTILE_FindClosestProjectileInSphere__FPC4VEC3fP4Moby(const VEC4 *center, float radius, Moby *ignore);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
                                                                 float pitch, int follow, float range, int priority, int loop);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Copies a matrix with its up row first. */
static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ const SOUND_ASSET_HANDLE *GlobalSound(int i)
{
    return &g_globalSoundHandle.sounds[i];
}

static __inline__ void RotateAround(MATRIX4 *m, const VEC4 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

void Arena3SentryTurret_Update__FP4Mobyf(Moby *self, float dt)
{
    TurretState *state = self->state;
    Moby *projectile;

    self->timer -= dt;
    switch (self->mode) {
    case 0:
        if (Arena3SentryTurret_UpdatePowerdown__FP4Mobyf(self, dt)) {
            self->mode = 1;
            state->on = 0;
        }
        break;
    case 1:
        if (Arena3SentryTurret_UpdatePowerup__FP4Mobyf(self, dt))
            self->mode = 2;
        break;
    case 2:
        if (Arena3SentryTurret_UpdateTargeting__FP4Mobyf(self, dt))
            self->mode = 3;
        break;
    case 3:
        if (Arena3SentryTurret_UpdateFire__FP4Mobyf(self, dt)) {
            self->mode = 4;
            state->activating = 0;
        }
        break;
    case 4:
        if (Arena3SentryTurret_UpdatePowerdown__FP4Mobyf(self, dt))
            self->mode = 0;
        break;
    }

    CopyMatrix(&self->matrix, &state->restMatrix);
    RotateAround(&self->matrix, &self->matrix.row[0], -state->yaw);
    RotateAround(&self->matrix, &self->matrix.row[1], state->pitch);

    projectile = PROJECTILE_FindClosestProjectileInSphere__FPC4VEC3fP4Moby(&self->matrix.row[3], 7.0f, 0);
    if (projectile != 0 && projectile->type->category == 11) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GlobalSound(6), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (++state->blockedShots > 10) {
            HUDHELP_ForgetHelpWasShown__Fi(-0xB0);
            HUDHELP_showHelp__FPCciUibT3(D_L14_002CFAA8, -0xB0, 0xFFFFFFFF, 1, 0);
            state->blockedShots = 0;
        }
    }
}
