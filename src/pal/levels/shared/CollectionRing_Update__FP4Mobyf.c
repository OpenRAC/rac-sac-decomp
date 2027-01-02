/* CollectionRing_Update__FP4Mobyf -- 580 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places a new ring against the world, then, while its section is drawn, lets
 * the player collect it, updates its flare and keeps it turning.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct RingState {
    float angle;                            /* 0x00 */
    char flare[0x30];                       /* 0x04 */
    VEC3 offset;                            /* 0x34 */
} RingState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    RingState *state;                       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x13];
    unsigned char group;                    /* 0x7B */
} Moby;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct AttentionGetter_FlareConfig {
    char pad_00[8];
    char cluster[0x98];                     /* 0x08 */
} AttentionGetter_FlareConfig;

struct DRAW_RenderContext;

extern Moby *g_cvPMoby;
extern SOUND_ASSET_HANDLE D_L08_00321978[];
extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[3];

extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *point, VEC3 *normal, VEC3 *push, VEC3 *contact, float *t, CollSurfaceInfo *surface, const VEC3 *center, float radius, int a, int b, int c, unsigned int groups, int e);
extern int VehicleSection_IsGroupRendering__Fi(int group);
extern int VehicleSection_GetCurrentGroupID__Fv(void);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void VehicleChallengeController_IncrementRingCount__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *cluster, const void *config, int count);
extern void CollectionRing_DrawCB__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle);

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void UpdateFlare(void *cluster, const AttentionGetter_FlareConfig *configs, int kind)
{
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(cluster, configs[kind].cluster, 2);
}

void CollectionRing_Update__FP4Mobyf(Moby *self, float dt)
{
    RingState *state = self->state;
    float step;

    self->flags &= ~0x20;
    if (self->mode == 0) {
        VEC3 normal;
        VEC3 contact;
        VEC3 point;
        CollSurfaceInfo surface;
        float t;

        if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&point, &normal, &state->offset, &contact, &t, &surface,
                &LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos, 0.6f, 0x20, 0, 0, 1 << self->group, 1)) {
            self->mode = 1;
            AddTo(&self->matrix.pos, &state->offset);
        } else {
            self->mode = 2;
        }
    }
    if (!VehicleSection_IsGroupRendering__Fi(self->group)) {
        self->flags |= 0x20;
        return;
    }
    if (self->group == VehicleSection_GetCurrentGroupID__Fv()
        && DistanceSquared(&self->matrix.pos, &g_cvPMoby->matrix.pos) <= 2.25f) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L08_00321978, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        VehicleChallengeController_IncrementRingCount__Fv();
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    UpdateFlare(state->flare, g_AttentionGetter_flareConfig, 2);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(CollectionRing_DrawCB__FPC18DRAW_RenderContextPv, self, 0);
    step = 6.0f * (1.0f / 50.0f);
    VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(&self->matrix, step);
    state->angle += step;
    if (state->angle >= 6.2831855f) {
        state->angle -= 6.2831855f;
    }
}
