/* CrateTeleporter_Update__FP4Mobyf -- 556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the states of a crate teleporter: the delay before the flash, the
 * spawn, the wait for the spawned object and the timed automatic start.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct {
    int spawnType;                  /* 0x00 */
    float delay;                    /* 0x04 */
    float radius;                   /* 0x08, squared */
} CrateTeleporterParams;

typedef struct {
    int unk_00;
} EffectCallbackManager;

struct Moby;

typedef struct {
    struct Moby *created;           /* 0x00 */
    int spawnType;                  /* 0x04 */
    void *callback;                 /* 0x08 */
    struct Moby *context;           /* 0x0C */
    unsigned char destroy;          /* 0x10 */
    char pad_11[3];
    unsigned char firstState;       /* 0x14 */
    char pad_15[3];
    EffectCallbackManager effects;  /* 0x18 */
} CrateTeleporterVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CrateTeleporterParams *params;  /* 0x54 */
    CrateTeleporterVars *vars;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct TeleportConfig TeleportConfig;

extern PLAYER *g_pActivePlayer;
extern TeleportConfig D_L01_002AEC78;

extern void CTP_SetState__FP4MobyUc(Moby *self, unsigned char state);
extern void Teleport_Spawn__FP4MobyPC14TeleportConfig(Moby *moby, const TeleportConfig *config);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(Moby *self, int spawnType, void *callback, Moby *other);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ unsigned char IsZero(float value)
{
    if (!(__builtin_fabsf(value) <= 1e-5f)) {
        return 0;
    }
    return 1;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void CrateTeleporter_Update__FP4Mobyf(Moby *self, float dt)
{
    CrateTeleporterVars *vars = self->vars;
    CrateTeleporterParams *params = self->params;
    float radius;

    if (vars->created != 0 && (vars->created->flags & 6)) {
        vars->created = 0;
    }
    if (vars->context != 0 && (vars->context->flags & 6)) {
        vars->context = 0;
    }

    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            CTP_SetState__FP4MobyUc(self, 2);
        }
        break;
    case 2:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            Teleport_Spawn__FP4MobyPC14TeleportConfig(self, &D_L01_002AEC78);
            CTP_SetState__FP4MobyUc(self, 3);
        }
        break;
    case 3:
        if (vars->destroy) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        if (vars->created == 0) {
            CTP_SetState__FP4MobyUc(self, vars->firstState);
        }
        break;
    case 4:
        radius = params->radius;
        if (!IsZero(radius) && DistanceSquared(&g_pActivePlayer->pos, &self->pos) < radius) {
            return;
        }
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->delay) {
            CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(self, params->spawnType, 0, 0);
            self->timer = 0.0f;
        }
        break;
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&vars->effects, self);
}
