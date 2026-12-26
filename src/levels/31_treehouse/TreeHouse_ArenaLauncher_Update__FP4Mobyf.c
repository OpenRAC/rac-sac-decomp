/* TreeHouse_ArenaLauncher_Update__FP4Mobyf -- 1136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the challenge prompt while the player stands close to the launcher and
 * faces it, starts the arena challenge on request, and draws the pulsing,
 * rotating icon in front of the launcher.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct LauncherIcon {
    float angle;                /* 0x00 */
    float spin;                 /* 0x04 */
    float phase;                /* 0x08 */
    float phaseSpeed;           /* 0x0C */
    float size;                 /* 0x10 */
    float sizeRange;            /* 0x14 */
} LauncherIcon;

typedef struct LauncherState {
    char pad_00[0x8];
    LauncherIcon icon;          /* 0x08 */
} LauncherState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x8];
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    LauncherState *state;       /* 0x58 */
    char pad_5C[0x14];
    float promptTime;           /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int D_L31_002869B0[];
extern int D_L31_002869C8[];
extern int D_L31_002869E0[];
extern VEC3 D_L31_002869F8[];
extern int D_L31_002FDB20;

extern float sqrtf(float x);
extern float sinf(float x);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FissPcN23i(int type, short x, short y, char *text, int a, int b, int c);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void Arena_StartChallenge__FUii(unsigned int arena, int challenge);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width,
    float height, unsigned int color, float angle, int flags);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Normalizes a vector and returns its length; a tiny one becomes the fallback. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float length;
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return length;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

static __inline__ void UpdateIcon(LauncherIcon *icon)
{
    icon->angle = WrapAngle(icon->angle + icon->spin);
    icon->phase = WrapAngle(icon->phase + icon->phaseSpeed);
}

static __inline__ void DrawIcon(const LauncherIcon *icon, const VEC3 *pos, unsigned int color)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, D_L31_002FDB20, 0, 1, 1, 1, 0, 3, 10, 0);
    float size = icon->size + icon->sizeRange * sinf(icon->phase);

    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, material, size, size, color, icon->angle, 0);
}

/* The second launcher needs a gadget mod before it can be used. */
static __inline__ int IsAvailable(const Moby *self)
{
    if (self->form == 1)
        return GADGET_IsModInstalled__FUiUi(8, 20);
    return 1;
}

void TreeHouse_ArenaLauncher_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    LauncherState *state = self->state;
    VEC3 toPlayer;
    VEC3 iconPos;
    float distance;
    float facing;

    Sub(&toPlayer, &player->pos, &self->pos);
    distance = Normalize(&toPlayer, &toPlayer, &self->forward);
    facing = Dot(&player->forward, &toPlayer);

    if (distance < 0.9f && facing < -0.5f) {
        char *text;
        int available;

        text = GetStr__Fi(self->promptTime < 1.5f ? D_L31_002869C8[self->form] : D_L31_002869E0[self->form]);
        HUD_PromptShow__FissPcN23i(2, 240, 120, text, 0, 0, 0);

        available = IsAvailable(self);

        if (HUD_PromptGetLastInput__FPCc(text) == 1 && available)
            Arena_StartChallenge__FUii(5, D_L31_002869B0[self->form]);

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&iconPos, self, &D_L31_002869F8[self->form]);
        UpdateIcon(&state->icon);
        if (available)
            DrawIcon(&state->icon, &iconPos, 0xFFFFDDDD);
        else
            DrawIcon(&state->icon, &iconPos, 0xFF0000FF);
    } else {
        self->promptTime = 0.0f;
    }
    self->promptTime += dt;
}
