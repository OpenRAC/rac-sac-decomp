/* GadgetTarget_Update__FP4Mobyf -- 928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the pulsing icon of a gadget target while it is on screen and not
 * switched off by its trigger, and emits a particle from time to time when the
 * player holds the matching gadget. The first call resolves the icon textures.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float pulse;                /* 0x70 */
} Moby;

typedef struct TargetParams {
    Moby *trigger;              /* 0x00 */
    unsigned int offMode;       /* 0x04 */
    unsigned int onMode;        /* 0x08 */
    unsigned char offWhenGone;  /* 0x0C */
    unsigned char onWhenAlive;  /* 0x0D */
    unsigned char off;          /* 0x0E */
} TargetParams;

typedef struct TargetState {
    float nextEmit;             /* 0x00 */
} TargetState;

typedef struct TargetData {
    unsigned int gadget;        /* 0x00 */
    char particle[0x48];        /* 0x04 */
    unsigned int texture;       /* 0x4C */
} TargetData;

typedef struct ItemDef {
    char pad_00[0x2C];
    int icon;                   /* 0x2C */
} ItemDef;

typedef struct PLAYER {
    char pad_00[0x344];
    unsigned int gadget;        /* 0x344 */
} PLAYER;

typedef struct Particle {
    float life;                 /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    void *config;               /* 0x10 */
} Particle;

extern unsigned char D_L11_00284898;
extern TargetData D_L11_00284708[5];
extern unsigned int D_L11_003C61F8;
extern int D_L11_00284700;
extern int g_ParticleTextureHandles[];
extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;

extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern TargetData *GadgetTarget_GetTargetData__FUi(unsigned int mode);
extern int GU_IsOnScreen__FPC4VEC3(VEC3 *pos);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(VEC3 *pos, unsigned int material, float w, float h,
                                                   unsigned int color, int alpha, float angle, int b);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);

static __inline__ void MulAdd(VEC3 *out, VEC3 *a, VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + rand() * (1.0f / 2147483648.0f) * range;
}

void GadgetTarget_Update__FP4Mobyf(Moby *self, float dt)
{
    TargetParams *params = self->params;
    TargetState *state = self->state;
    Moby *trigger;
    PLAYER *player;
    TargetData *data;
    VEC3 cardPos;
    unsigned int gadget;
    unsigned int color;
    float t;

    if (D_L11_00284898) {
        unsigned int i;

        for (i = 0; i < 5; i++) {
            if (D_L11_00284708[i].gadget == 0)
                D_L11_00284708[i].texture =
                    DRAW_SetMaterialTexHandle__FUii(D_L11_003C61F8, g_ParticleTextureHandles[327]);
            else
                D_L11_00284708[i].texture = DRAW_SetMaterialTexHandle__FUii(
                    D_L11_003C61F8, GADGET_GetDataDef__FUi(D_L11_00284708[i].gadget)->icon);
        }
        D_L11_00284898 = 0;
    }

    trigger = params->trigger;
    if (trigger != 0) {
        if (!params->off) {
            if (params->offWhenGone && (trigger->flags & 0xF) != 1)
                params->off = 1;
            else if (params->offMode == trigger->mode)
                params->off = 1;
        } else if (trigger->flags & 1) {
            if (params->onWhenAlive)
                params->off = 0;
            else if (params->onMode == trigger->mode)
                params->off = 0;
        }
    }
    if (params->off)
        return;

    player = g_pActivePlayer;
    data = GadgetTarget_GetTargetData__FUi(self->mode);
    if (!GU_IsOnScreen__FPC4VEC3(&self->pos))
        return;

    gadget = player->gadget;
    self->pulse += 0.01f;
    if (self->pulse > 1.0f)
        self->pulse = 0.0f;
    t = self->pulse;
    if (t < 0.5f)
        t = t * 2.0f;
    else
        t = 1.0f - (t - 0.5f) * 2.0f;
    color = COLOR_Lerp__FUiUif(0x33FFFFFF, 0xFFFFFFFF, t);
    MulAdd(&cardPos, &self->pos, &self->forward, 0.35f);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&cardPos, data->texture, 0.28f, 0.28f, color, 0x96, 0.0f, 1);

    if (gadget == self->mode) {
        if (g_frameCount >= state->nextEmit) {
            int count;
            void *config = data->particle;
            Particle *p = PAR_Emit__FPiii(&count, D_L11_00284700, 1);
            float delay;

            if (count != 0) {
                p->life = 1.0f;
                p->pos = self->pos;
                p->config = config;
            }
            delay = RandRange(8.0f, 18.0f);
            state->nextEmit = g_frameCount + delay;
        }
    }
}
