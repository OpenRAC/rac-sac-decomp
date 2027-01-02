/* AmmoTeleporter_Update__FP4Mobyf -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for the player to stand in the trigger while short of ammo, then plays the
 * teleport effect and drops an ammo pickup on the pad.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct AmmoTeleporterParams {
    void *trigger;                  /* 0x00 */
    Moby *pad;                      /* 0x04 */
} AmmoTeleporterParams;

typedef struct GadgetLevel {
    char pad_00[0x48];
    unsigned int ammoType;          /* 0x48 */
} GadgetLevel;

typedef struct GadgetData {
    char pad_00[0x10];
    GadgetLevel *levels[19];        /* 0x10 */
    int level;                      /* 0x5C */
} GadgetData;

typedef struct AmmoTeleporterState {
    int unk_00;
    GadgetData *gadget;             /* 0x04 */
    unsigned int gadgetId;          /* 0x08 */
    Moby *pickup;                   /* 0x0C */
    unsigned char teleporting;      /* 0x10 */
} AmmoTeleporterState;

typedef struct PickupParams {
    int unk_00;
    int unk_04;
    int unk_08;
    char pad_0C[4];
    float unk_10;                   /* 0x10 */
    char pad_14[4];
    unsigned char gadgetId;         /* 0x18 */
} PickupParams;

typedef struct PlayerHolder {
    Moby *current;
} PlayerHolder;

typedef struct TeleportConfig TeleportConfig;

extern PlayerHolder g_pActivePlayer;
extern const char D_L01_002A6938[];
extern const TeleportConfig D_L01_002AAA78[];

extern void AmmoTeleporter_PostAnimCallback__FP4Moby(Moby *moby);
extern int AmmoTeleporter_ShouldTeleportAmmo__FP4Moby(Moby *moby);
extern Moby *PowerupShared_Spawn__FUiUiPC7MATRIX4(unsigned int type, unsigned int id, const void *matrix);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC4 *point);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int force, unsigned int unk);
extern void Teleport_Spawn__FP4MobyPC14TeleportConfig(Moby *moby, const TeleportConfig *config);

/* Shows a help message under the given help id. */
#define SHOW_HELP(text, id, flags) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, flags, 1, 0); \
    } while (0)

static __inline__ void CopyVec(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void AmmoTeleporter_Update__FP4Mobyf(Moby *self, float dt)
{
    AmmoTeleporterState *state = self->state;
    AmmoTeleporterParams *params = self->params;

    AmmoTeleporter_PostAnimCallback__FP4Moby(self);
    if (state->pickup != 0 && (state->pickup->flags & 7) != 1) {
        state->pickup = 0;
    }

    if (state->teleporting) {
        if (self->timer > 20.0f) {
            if (state->pickup == 0) {
                GadgetData *gadget = state->gadget;
                PickupParams *pickup;

                state->pickup = PowerupShared_Spawn__FUiUiPC7MATRIX4(
                    0x23823240, gadget->levels[gadget->level]->ammoType, params->pad);
                pickup = state->pickup->params;
                pickup->gadgetId = state->gadgetId;
                pickup->unk_10 = 0.5f;
                pickup->unk_00 = 0;
                pickup->unk_04 = 0;
                pickup->unk_08 = 0;
                CopyVec(&state->pickup->pos, &params->pad->pos);
                state->pickup->pos.y += 0.2f;
            }
            state->gadget = 0;
            state->teleporting = 0;
            self->timer = 0.0f;
        }
    } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.current->pos)) {
        if (self->timer > 250.0f) {
            if (state->gadget == 0) {
                switch (self->mode) {
                case 0:
                    state->gadgetId = 12;
                    break;
                case 1:
                    state->gadgetId = 11;
                    break;
                case 2:
                    state->gadgetId = 13;
                    break;
                case 3:
                    state->gadgetId = 15;
                    break;
                }
                state->gadget = GADGET_GetData__FUi(state->gadgetId);
            }
            if (AmmoTeleporter_ShouldTeleportAmmo__FP4Moby(self)) {
                SHOW_HELP(D_L01_002A6938, -0x6D, 0xFFFFFFFF);
                Teleport_Spawn__FP4MobyPC14TeleportConfig(params->pad, D_L01_002AAA78);
                state->teleporting = 1;
                self->timer = 0.0f;
            }
        }
    }
    self->timer += 1.0f;
}
