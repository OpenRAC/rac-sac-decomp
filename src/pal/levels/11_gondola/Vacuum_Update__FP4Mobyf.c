/* Vacuum_Update__FP4Mobyf -- 1700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the vacuum gun and locks its reticle on, counts its delays down, turns
 * the fire button into sucking or launching, and shows the matching help.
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

typedef struct PadState {
    char pad_00[0x14];              /* 0x00 */
    unsigned int held;              /* 0x14 */
    unsigned int pressed;           /* 0x18 */
} PadState;

typedef struct PLAYER {
    char pad_000[0x30];             /* 0x000 */
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x44];             /* 0x03C */
    PadState pad;                   /* 0x080 */
    char pad_09C[0x110];            /* 0x09C */
    VEC3 faceDir;                   /* 0x1AC */
    char pad_1B8[0xAC];             /* 0x1B8 */
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct PlayerFlags {
    unsigned int bits;              /* 0x00 */
    unsigned int pad_04[3];         /* 0x04 */
} PlayerFlags;

typedef struct GlobalVars {
    char pad_00[0x42];              /* 0x00 */
    unsigned short altFire;         /* 0x42 */
} GlobalVars;

typedef struct Moby {
    char pad_00[0x30];              /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];               /* 0x3C */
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
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_SetTargetAcquired__FP6PLAYER(PLAYER *player);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, VEC3 *dir, const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const void *config);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int flags, float alpha);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void Vacuum_StartFireComet__FP4MobyT0(Moby *self, Moby *target);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int force, int queue);
extern void HUDMOOTATOR_Refresh__FfUcf(float fraction, unsigned char icon, float rate);

extern GlobalVars *pGV;
typedef struct HelpCounter {
    int count;
} HelpCounter;

extern HelpCounter D_L11_00285A64;
extern HelpCounter D_L11_00285A68;
extern const char D_L11_002C3810[];
extern const char D_L11_002C3828[];
extern const char D_L11_002C78B0[];
extern const SOUND_ASSET_HANDLE D_L11_003CAFB8;
extern const SOUND_ASSET_HANDLE D_L11_003CAFC8;

#define SHOW_HELP(text, id) do { \
    HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
} while (0)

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

void Vacuum_Update__FP4Mobyf(Moby *self, float dt)
{
    VacuumState *state = self->state;
    PLAYER *player = state->player;
    GadgetData *data = GADGET_GetData__FUi(20);
    GadgetDef *def = GADGET_GetDataDef__FUi(20);
    int firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);
    VEC4 dir = PLAYER_GetAimMatrix__FP6PLAYER(player)->row[2];

    if (state->firing) {
        if (state->target) {
            Subtract((VEC3 *)&dir, &state->target->pos, &state->nozzle);
            Normalize((VEC3 *)&dir);
        }
    } else if (state->mode == 1) {
        state->target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
            player, (VEC3 *)&dir, PLAYER_GetAimMatrix__FP6PLAYER(player), &state->nozzle, 30.0f, firstPerson, D_L11_002C78B0);
    } else {
        state->target = 0;
    }

    if (state->target) {
        VEC3 targetPos;

        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &targetPos, 1, 0);
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
        Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, &targetPos, 0, 1.0f);
        FIRSTPERSON_SetTargetAcquired__FP6PLAYER(player);
        player->abilities |= 0x20000;
        Subtract(&player->faceDir, &state->target->pos, &player->pos);
        player->faceDir.y = 0.0f;
        Normalize(&player->faceDir);
    }

    state->cooldown -= 1.0f;
    if (state->cooldown < 0.0f) {
        state->cooldown = 0.0f;
    }
    state->suckDelay -= 1.0f;
    if (state->suckDelay < 0.0f) {
        state->suckDelay = 0.0f;
    }
    state->fireDelay -= 1.0f;
    if (state->fireDelay < 0.0f) {
        state->fireDelay = 0.0f;
    }

    if ((PLAYER_GetFlags__FP6PLAYER(player).bits & 0x20) && state->cooldown == 0.0f) {
        PadState *pad = &player->pad;

        if ((pad->held & 0x40) || (pGV->altFire && (pad->held & 0x200))) {
            if (state->mode == 0) {
                if (self->phase != 1) {
                    state->startVortex = 1;
                    self->phase = 1;
                    state->holdFrames = 0;
                    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CAFB8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                } else if (data->ammo >= def->maxAmmo) {
                    self->phase = 0;
                    state->mode = 1;
                    state->fireHelpTimer = 100;
                    MOBY_StopSound__FUi(state->sound);
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CAFC8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                } else {
                    state->holdFrames++;
                }
            } else if (((pad->pressed & 0x40) || (pGV->altFire && (pad->pressed & 0x200)))
                       && state->mode == 1 && data->ammo != 0) {
                D_L11_00285A68.count++;
                Vacuum_StartFireComet__FP4MobyT0(self, state->target);
                state->suckHelpTimer = -1;
            } else if (state->fireHelpTimer > 0) {
                state->fireHelpTimer--;
                if (state->fireHelpTimer <= 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x21);
                    HUDHELP_showHelp__FPCciUibT3(0, -0x21, 0xFFFFFFFF, 1, 0);
                }
            }
        } else {
            if (D_L11_00285A68.count < 5 && state->holdFrames > 0) {
                if (state->holdFrames < 12) {
                    state->holdFrames = 0;
                    D_L11_00285A64.count++;
                    if (D_L11_00285A64.count >= 5) {
                        SHOW_HELP(D_L11_002C3810, -0xB1);
                    }
                } else {
                    state->holdFrames = 0;
                    D_L11_00285A64.count = 0;
                }
            }
            state->fireHelpTimer = -1;
            MOBY_StopSound__FUi(state->sound);
            self->phase = 0;
            if (data->ammo != 0) {
                state->mode = 1;
            }
        }
    } else {
        if (self->phase == 1) {
            MOBY_StopSound__FUi(state->sound);
        }
        self->phase = 0;
    }

    if (state->suckHelpTimer > 0) {
        state->suckHelpTimer--;
        if (state->suckHelpTimer == 0) {
            SHOW_HELP(D_L11_002C3828, -0x123);
        }
    }

    HUDMOOTATOR_Refresh__FfUcf((float)data->ammo / (float)def->maxAmmo, 2, 0.0001f);
}
