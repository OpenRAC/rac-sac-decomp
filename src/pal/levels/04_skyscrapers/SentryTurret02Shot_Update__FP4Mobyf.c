/* SentryTurret02Shot_Update__FP4Mobyf -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a turret shot along its path, destroys it when it is too old or hits something,
 * and keeps its flight sound at its position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ShotContent {
    char pad_00[8];
    unsigned int sound;                     /* 0x08 */
    unsigned char hasSound;                 /* 0x0C */
} ShotContent;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 direction;                         /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    ShotContent *content;                   /* 0x58 */
    char pad_5C[0x14];
    float age;                              /* 0x70 */
} Moby;

struct DRAW_RenderContext;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef void (*RenderCallback)(const struct DRAW_RenderContext *context, void *data);

extern const SOUND_ASSET_HANDLE D_L04_003D1540;
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void SentryTurret02Shot_RenderCallback__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(RenderCallback callback, void *data, unsigned int flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int func_L04_1197E0(Moby *moby);
extern void SentryTurret02Shot_Impact__FP4Moby(Moby *moby);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *asset, const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

void SentryTurret02Shot_Update__FP4Mobyf(Moby *self, float dt)
{
    ShotContent *content = self->content;
    VEC3 step;

    Scale(&step, &self->direction, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (10.0f * (1.0f / 25.0f)));
    AddTo(&self->pos, &step);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(SentryTurret02Shot_RenderCallback__FPC18DRAW_RenderContextPv, self, 0);

    self->age += 1.0f / 25.0f;
    if (self->age >= 5.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }

    if (func_L04_1197E0(self)) {
        SentryTurret02Shot_Impact__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else if (content->hasSound) {
        if (!SOUND_IsHandleValid__FUi(content->sound)) {
            content->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D1540, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            SOUND_SetPosition__FUiPC4VEC3(content->sound, &self->pos);
        }
    }
}
