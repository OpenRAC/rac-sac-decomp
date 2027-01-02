/* ClankVehicleHover_UpdateWeapons__FP4Mobyb -- 928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the weapons of a hovering vehicle: shows the ammo counters, drops a mine when its
 * button is pressed, keeps the reticles locked on the targets while there are torpedoes left
 * and no salvo is under way, and when the fire button is pressed fires a salvo of torpedoes
 * one after the other.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;
typedef struct Reticle { char pad_00[0x28]; } Reticle;
typedef struct ClankVehicleHoverAutoAimConfig { char pad_00[4]; } ClankVehicleHoverAutoAimConfig;

typedef struct Class {
    char pad_00[0x30];
    unsigned int nameHash;              /* 0x30 */
} Class;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    Class *class_40;                    /* 0x40 */
    char pad_44[0x14];
    struct ClankVehicle *state;         /* 0x58 */
} Moby;

typedef void (*FireCallback)(const VEC3 *pos, const VEC4 *direction, Moby *target, Moby *owner);

typedef struct ClankVehicleConfig {
    char pad_00[0x88];
    int shotCount;                      /* 0x88 */
    FireCallback fire;                  /* 0x8C */
} ClankVehicleConfig;

typedef struct ClankVehicle {
    char pad_00[0x74];
    int flags;                          /* 0x74 */
    char pad_78[0x74];
    const ClankVehicleConfig *config;   /* 0xEC */
    char pad_F0[0xC];
    int torpedoes;                      /* 0xFC */
    int mines;                          /* 0x100 */
    Reticle reticles[4];                /* 0x104 */
    Moby *targets[4];                   /* 0x1A4 */
    int targetCount;                    /* 0x1B4 */
    int timer;                          /* 0x1B8 */
    int shot;                           /* 0x1BC */
    unsigned char firing;               /* 0x1C0 */
} ClankVehicle;

typedef struct PLAYER {
    char pad_00[0x98];
    int buttonsPressed;                 /* 0x98 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const ClankVehicleHoverAutoAimConfig D_L17_001FABD8;
extern const SOUND_ASSET_HANDLE g_rssSoundHandle[];
extern const VEC3 D_L17_00230E98;
extern const VEC3 D_L17_00230EA8[];
extern const int D_L17_00230ED8[];
/* "ht_vehicle_mine_drop" */
extern const char D_L17_0022ED10[];

extern void HUD_SetAmmoCounterIcon__Fi(int icon);
extern void HUD_SetAmmoCounterAmmount__Fi(int count);
extern void HUD_SetAmmoCounterMaxAmmo__Fi(int count);
extern void HUD_ShowAmmoCounter__Fi(int time);
extern void HUD_SetAmmoCounterIcon_R__Fi(int icon);
extern void HUD_SetAmmoCounterAmmount_R__Fi(int count);
extern void HUD_SetAmmoCounterMaxAmmo_R__Fi(int count);
extern void HUD_ShowAmmoCounter_R__Fi(int time);
extern void HUD_HideBoltCounter__FUi(unsigned int time);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VehicleMine_Create__FPC4VEC3Ui(const VEC3 *pos, unsigned int name);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(Moby **targets, int count, const MATRIX4 *matrix, const ClankVehicleHoverAutoAimConfig *config);
extern const VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *moby);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *pos, int a, int b);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int on, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int a, float scale);

#define SHOW_HELP(text, id)                                       \
    do {                                                          \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ const SOUND_ASSET_HANDLE *GetSound(int index)
{
    return &g_rssSoundHandle[index];
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* The point to aim at: obstacles have their own, other mobies the usual one. */
static __inline__ void GetTargetPos(Moby *target, VEC3 *pos)
{
    if (target->class_40->nameHash == 0xC469A500) {
        VEC_Copy(pos, VehicleObstacle_GetTargetPos__FP4Moby(target));
    } else {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, pos, 1, 0);
    }
}

void ClankVehicleHover_UpdateWeapons__FP4Mobyb(Moby *moby, int active)
{
    ClankVehicle *self = moby->state;
    const ClankVehicleConfig *config = self->config;
    PLAYER *player = g_pActivePlayer;
    int isBoat = moby->class_40->nameHash == 0x85FDADD9;
    VEC3 pos;

    HUD_SetAmmoCounterIcon__Fi(isBoat ? 0x3D : 0x3E);
    HUD_SetAmmoCounterAmmount__Fi(self->mines);
    HUD_SetAmmoCounterMaxAmmo__Fi(8);
    HUD_ShowAmmoCounter__Fi(75);
    HUD_SetAmmoCounterIcon_R__Fi(0x37);
    HUD_SetAmmoCounterAmmount_R__Fi(self->torpedoes);
    HUD_SetAmmoCounterMaxAmmo_R__Fi(12);
    HUD_ShowAmmoCounter_R__Fi(75);
    HUD_HideBoltCounter__FUi(3);

    if (!(self->flags & 1) && (player->buttonsPressed & 0x40) && self->mines > 0) {
        self->mines--;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->matrix, &D_L17_00230E98);
        VehicleMine_Create__FPC4VEC3Ui(&pos, isBoat ? 0xA23251C5 : 0x41B5C136);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(16), 1.0f, 1.0f, 1, 1.0f,
            0, 0);
        SHOW_HELP(D_L17_0022ED10, -0x197);
    }

    if (!active) {
        self->firing = 0;
        return;
    }

    if (!(self->flags & 0x41) && self->torpedoes != 0 && !self->firing) {
        int fire;
        int i;

        self->targetCount = ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(
            self->targets, config->shotCount, &moby->matrix, &D_L17_001FABD8);
        fire = (player->buttonsPressed >> 4) & 1;
        for (i = 0; i < self->targetCount; i++) {
            GetTargetPos(self->targets[i], &pos);
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&self->reticles[i], 1, self->targets[i], 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&self->reticles[i], &pos, 0, 1.0f);
        }
        if (fire) {
            self->firing = 1;
            self->torpedoes--;
            self->shot = 0;
            self->timer = 0;
        }
    }

    if (self->firing) {
        self->timer++;
        while (self->timer >= D_L17_00230ED8[self->shot]) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->matrix, &D_L17_00230EA8[self->shot]);
            if (self->targetCount != 0) {
                config->fire(&pos, &moby->matrix.row[2],
                    self->targets[self->shot % self->targetCount], moby);
            } else {
                config->fire(&pos, &moby->matrix.row[2], 0, moby);
            }
            self->shot++;
            if (self->shot >= config->shotCount) {
                self->firing = 0;
                return;
            }
        }
    }
}
