/* HoloMonocle_MeatAndPotatoes__FPv -- 3772 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Main display of the holo monocle, drawn while the player looks at a target.
 * Marks the target with a frame, tells whether it can be copied or why not (with a
 * help line now and then), takes its appearance when the button is pressed, and marks
 * the details of the enemy that are in view, going round them one after the other.
 *
 * As in the retail code, the render context is asked for once for every value, also for the values
 * that are never used (the depth of the center and the third column of the matrix). The position of
 * a detail is copied to the stack and never read there, and the distance that the ray cast gives
 * back is never read.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;
typedef struct AglTexture AglTexture;
typedef struct DrawObj DrawObj;

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct EnemyVariant {
    unsigned int type;                      /* 0x00 */
    unsigned int form;                      /* 0x04 */
} EnemyVariant;

typedef struct EnemyDetail {
    char pad_00[0x10];
    int hiddenBit;                          /* 0x10 */
    int mode;                               /* 0x14 */
    int textId;                             /* 0x18 */
    char pad_1C[8];
} EnemyDetail;

typedef struct MonocleEnemyInfo {
    EnemyVariant variants[4];               /* 0x000 */
    char pad_20[0x10];
    int hasTarget;                          /* 0x030 */
    float targetRadius;                     /* 0x034 */
    char pad_38[0x14];
    EnemyDetail details[8];                 /* 0x04C */
    int firstNameId;                        /* 0x16C */
    int lastNameId;                         /* 0x170 */
    int textId_174;
    int textId_178;
    int textId_17C;
} MonocleEnemyInfo;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[7];
    unsigned char mode;                     /* 0x47 */
    char pad_48[0x10];
    struct MonocleState *state;             /* 0x58 */
    char pad_5C[0x18];
    unsigned short hiddenParts;             /* 0x74 */
} Moby;

typedef struct MonocleState {
    struct PLAYER *player;                  /* 0x000 */
    float fov;                              /* 0x004 */
    float maxFov;                           /* 0x008 */
    Moby *target;                           /* 0x00C */
    VEC3 targetPos;                         /* 0x010 */
    VEC3 weakPos[8];                        /* 0x01C */
    unsigned char weakVisible[8];           /* 0x07C */
    int detailIndex;                        /* 0x084 */
    VEC2 mark;                              /* 0x088 */
    int detailChars;                        /* 0x090 */
    float lineProgress;                     /* 0x094 */
    float detailTime;                       /* 0x098 */
    unsigned int detailLength;              /* 0x09C */
    int chars;                              /* 0x0A0 */
    char pad_A4[0x44];
    int enemy;                              /* 0x0E8 */
    int variant;                            /* 0x0EC */
    char pad_F0[0x14];
    unsigned int lastCheckInfo;             /* 0x104 */
} MonocleState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x124];
    unsigned char cameraMoving;             /* 0x38C */
    char pad_38D[3];
    VEC3 cameraPos;                         /* 0x390 */
    VEC3 cameraDir;                         /* 0x39C */
} PLAYER;

typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY, centerZ;        /* 0xC0 */
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct HitDistance { float value; } HitDistance;
typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;
extern PLAYER *g_pActivePlayer;
extern const MonocleEnemyInfo D_L01_003ACEB8[];
extern const char D_L01_002A4D20[];
extern const VEC3 D_L01_002AC498;
extern const SOUND_ASSET_HANDLE D_L01_003AFED0;
extern const SOUND_ASSET_HANDLE D_L01_003AFED8;
extern const char D_L01_002A8028[];
extern const char D_L01_002A8040[];
extern const char D_L01_002A8058[];
extern const char D_L01_002A8068[];
extern int CLANK_IsDying__FP6PLAYER(PLAYER *player);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern unsigned int strlen(const char *s);
extern unsigned int CHEAT_IsActive__FUi(unsigned int cheat);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int HoloMonocle_CanDuplicate__FP4MobyT0iiii(Moby *self, Moby *target, int left, int top, int right, int bottom);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern Moby *HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(const MonocleEnemyInfo *info, Moby *enemy, int instant);
extern const char *GetStr__Fi(int id);
extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int hash);
extern unsigned int TEXMGR_GetWidth__FP10AglTexture(AglTexture *texture);
extern unsigned int TEXMGR_GetHeight__FP10AglTexture(AglTexture *texture);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HoloMonocle_ResetDetailTextBox__FP4Mobyb(Moby *self, int full);
extern void HoloMonocle_ExtraHUDElements__FP4Moby(Moby *self);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Gives the direction of a vector; false when it is too short to have one. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (lengthSquared < 1.0f / 1048576.0f) {
        return 0;
    }
    Scale(out, v, 1.0f / sqrtf(lengthSquared));
    return 1;
}

static __inline__ float RandFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

/* Once in a while, when the reason is a new one and no help is on the screen. */
static __inline__ char WantsHelp(unsigned int lastReason, unsigned int reason)
{
    long wanted = 0;

    if (!HUDHELP_IsHelpShowing__Fv()) {
        int isNew = lastReason != reason;

        if (isNew && RandFloat() < 0.1f)
            wanted = 1;
    }
    return wanted;
}

static __inline__ unsigned char GetBit(int bits, int bit)
{
    return (bits >> bit) & 1;
}

static __inline__ void Set2(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void Copy2(VEC2 *out, const VEC2 *v)
{
    out->x = v->x;
    out->y = v->y;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void HoloMonocle_MeatAndPotatoes__FPv(Moby *self)
{
#define PLAY_SOUND(moby, sound) MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound, 1.0f, 1.0f, 1, 1.0f, 0, 0)
#define SHOW_HELP(text, id) do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); } while (0)

/* The rectangle a sphere covers on the screen, from its middle; leaves when it cannot be seen. */
#define PROJECT(p, radius, fail) \
    do { \
        float sx, sy, w, inv, extent, px, py, extentX, extentY, cx, cy, dx, dy; \
        sx = (p).x * m00 + (p).y * m10 + (p).z * m20 + m30; \
        sy = (p).x * m01 + (p).y * m11 + (p).z * m21 + m31; \
        w = (p).x * m03 + (p).y * m13 + (p).z * m23 + m33; \
        if (w < 0.1f) \
            goto fail; \
        inv = 1.0f / w; \
        extent = (radius) * inv; \
        px = sx * inv; \
        py = sy * inv; \
        extentX = scaleX * extent; \
        extentY = scaleY * extent; \
        cx = centerX + px; \
        cy = centerY + py; \
        left = cx - extentX; \
        top = cy - extentY; \
        right = cx + extentX; \
        bottom = cy + extentY; \
        dx = fabsf(px) - extentX; \
        dy = fabsf(py) - extentY; \
        if (limitX < dx || limitY < dy) \
            goto fail; \
    } while (0)

    PLAYER *player = g_pActivePlayer;
    MonocleState *state = self->state;
    const MonocleEnemyInfo *info = &D_L01_003ACEB8[state->enemy];
    unsigned int color;
    const char *message;
    int showMessage;
    VEC3 eye;
    int left, top, right, bottom;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;

    if (CLANK_IsDying__FP6PLAYER(player))
        return;
    HUD_SetUseEncodedTextColorTo__Fb(0);
    color = 0x22444444;
    message = D_L01_002A4D20;
    showMessage = 0;
    if (player->cameraMoving)
        AddScaled(&eye, &player->cameraPos, &player->cameraDir, 0.02f);
    else
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&eye, &self->matrix, &D_L01_002AC498);
    centerX = DRAW_GetRenderContext__Fb(0)->centerX;
    centerY = DRAW_GetRenderContext__Fb(0)->centerY;
    centerZ = DRAW_GetRenderContext__Fb(0)->centerZ;
    limitX = DRAW_GetRenderContext__Fb(0)->limitX;
    limitY = DRAW_GetRenderContext__Fb(0)->limitY;
    scaleX = DRAW_GetRenderContext__Fb(0)->scaleX;
    scaleY = DRAW_GetRenderContext__Fb(0)->scaleY;
    m00 = DRAW_GetRenderContext__Fb(0)->m[0][0];
    m01 = DRAW_GetRenderContext__Fb(0)->m[0][1];
    m02 = DRAW_GetRenderContext__Fb(0)->m[0][2];
    m03 = DRAW_GetRenderContext__Fb(0)->m[0][3];
    m10 = DRAW_GetRenderContext__Fb(0)->m[1][0];
    m11 = DRAW_GetRenderContext__Fb(0)->m[1][1];
    m12 = DRAW_GetRenderContext__Fb(0)->m[1][2];
    m13 = DRAW_GetRenderContext__Fb(0)->m[1][3];
    m20 = DRAW_GetRenderContext__Fb(0)->m[2][0];
    m21 = DRAW_GetRenderContext__Fb(0)->m[2][1];
    m22 = DRAW_GetRenderContext__Fb(0)->m[2][2];
    m23 = DRAW_GetRenderContext__Fb(0)->m[2][3];
    m30 = DRAW_GetRenderContext__Fb(0)->m[3][0];
    m31 = DRAW_GetRenderContext__Fb(0)->m[3][1];
    m32 = DRAW_GetRenderContext__Fb(0)->m[3][2];
    m33 = DRAW_GetRenderContext__Fb(0)->m[3][3];

    if (info->hasTarget) {
        unsigned int width, height;
        short size;

        PROJECT(state->targetPos, info->targetRadius, drawTarget);
        left += 240;
        right += 240;
        top += 136;
        bottom += 136;
        if (CHEAT_IsActive__FUi(3)) {
            int swap = left;

            left = right;
            right = swap;
        }
        width = right - left;
        height = bottom - top;
        size = height < width ? width : height;
        right = left + size;
        bottom = top + size;
        if (width > 120) {
            int x = (width >> 1) + left;
            int y = (height >> 1) + top;

            left = x - 60;
            top = y - 60;
            right = x + 60;
            bottom = y + 60;
        }
        {
            CollSurfaceInfo surface;
            VEC3 dir;
            HitDistance hit = { 0.0f };

            Sub(&dir, &state->targetPos, &eye);
            if (!Normalize(&dir, &dir))
                return;
            if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit.value, &surface, &eye, &dir, 40.0f, 40, 0, player->moby, 0, 0) && surface.kind == 2 && surface.moby == state->target) {
                unsigned int lastCheckInfo = state->lastCheckInfo;

                state->lastCheckInfo = HoloMonocle_CanDuplicate__FP4MobyT0iiii(self, surface.moby, left, top, right, bottom);
                if (lastCheckInfo == 0 && state->lastCheckInfo != 0)
                    PLAY_SOUND(self, &D_L01_003AFED0);
                switch (state->lastCheckInfo) {
                case 0:
                    if (lastCheckInfo != 0) {
                        PLAY_SOUND(self, &D_L01_003AFED8);
                        if (!HUDHELP_IsHelpShowing__Fv() && RandFloat() < 0.1f) {
                            if (rand() & 1)
                                SHOW_HELP(D_L01_002A8028, -380);
                            else
                                SHOW_HELP(D_L01_002A8040, -381);
                        }
                    }
                    if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) && (player->abilities & 0x20)) {
                        PLAY_SOUND(player->moby, &D_L01_003AFED8);
                        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
                        HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(info, state->target, 0);
                    }
                    message = GetStr__Fi(7000);
                    color = 0xFF11DD40;
                    showMessage = 1;
                    break;
                case 1:
                    message = GetStr__Fi(7001);
                    color = 0xFF1020DF;
                    showMessage = 1;
                    break;
                case 4:
                    message = GetStr__Fi(7002);
                    color = 0xFF1020DF;
                    showMessage = 1;
                    break;
                case 2:
                    if (WantsHelp(lastCheckInfo, 2))
                        SHOW_HELP(D_L01_002A8058, -379);
                    message = GetStr__Fi(7003);
                    color = 0xFF1020DF;
                    showMessage = 1;
                    break;
                case 3:
                    message = GetStr__Fi(7004);
                    color = 0xFF1020DF;
                    showMessage = 1;
                    break;
                case 5:
                    if (WantsHelp(lastCheckInfo, 5))
                        SHOW_HELP(D_L01_002A8068, -378);
                    message = GetStr__Fi(7005);
                    color = 0xFF1020DF;
                    showMessage = 1;
                    break;
                }
            }
        }
    } else {
        left = 180;
        right = 300;
        top = 76;
        bottom = 196;
    }
drawTarget:
    {
        unsigned int frameColor = (color & 0xFFFFFF) | 0x70000000;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetTextureIDUseTxtName__14DrawObjManagerUi(0x98165F4E), left, top, right, bottom, frameColor);
    }
    {
        unsigned char visible[8];
        VEC2 points[8];
        unsigned int i;
        int detail;

        for (i = 0; i < 8; i++) {
            int selected = i == state->detailIndex;

            if (state->weakVisible[i]
                && (info->details[i].mode == -1 || info->details[i].mode == state->target->mode)
                && (info->details[i].hiddenBit == -1 || GetBit(~state->target->hiddenParts, info->details[i].hiddenBit))) {
                VEC3 pos;
                HUD_BoundingBox16 box;
                int left, top, right, bottom, x, y, half, boxLeft, boxRight;

                Copy3(&pos, &state->weakPos[i]);
                PROJECT(pos,
                    0.1f, hidden);
                left += 240;
                right += 240;
                top += 136;
                bottom += 136;
                if (CHEAT_IsActive__FUi(3)) {
                    int swap = left;

                    left = right;
                    right = swap;
                }
                x = (right - left) / 2 + left;
                y = (bottom - top) / 2 + top;
                Set2(&points[i], x, y);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3C, &box, 0.0f);
                half = GetWidth__17HUD_BoundingBox16(&box) >> 1;
                boxLeft = GetCenterX__17HUD_BoundingBox16(&box) - half;
                boxRight = GetCenterX__17HUD_BoundingBox16(&box) + half;
                if (x < boxLeft || y < 0 || x > boxRight || y > 272)
                    goto hidden;
                {
                    unsigned short width = TEXMGR_GetWidth__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5));
                    unsigned short height = TEXMGR_GetHeight__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5));
                    unsigned short u0 = selected ? 0 : width >> 1;
                    unsigned short u1 = selected ? width >> 1 : width;

                    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5),
                        x - 5, y - 5, x + 5, y + 5, u0, 0, u1, height, 0xFFFFD148);
                }
                visible[i] = 1;
            } else {
            hidden:
                visible[i] = 0;
            }
        }
        state->detailChars += 2;
        state->detailTime += 1.0f / 25.0f;
        state->chars += 2;
        detail = state->detailIndex;
        if (detail != -1 && !visible[detail]) {
            unsigned int index;
            unsigned int n;

            HoloMonocle_ResetDetailTextBox__FP4Mobyb(self, 1);
            index = detail + 1;
            for (n = 0; n < 8; n++, index++) {
                unsigned int next = index & 7;

                if (visible[next]) {
                    state->detailIndex = next;
                    Copy2(&state->mark, &points[state->detailIndex]);
                    break;
                }
            }
        } else if (state->detailTime >= state->detailLength * 0.1f || state->detailIndex == -1) {
            const MonocleEnemyInfo *enemy = &D_L01_003ACEB8[state->enemy];
            int current = state->detailIndex;
            unsigned int index;
            unsigned int n;

            for (n = 0, index = current + 1; n < 8; n++, index++) {
                unsigned int next = index & 7;

                if (visible[next]) {
                    state->detailIndex = next;
                    Copy2(&state->mark, &points[state->detailIndex]);
                    state->detailLength = strlen(GetStr__Fi(enemy->details[next].textId));
                    break;
                }
            }
            if (state->detailIndex != current)
                HoloMonocle_ResetDetailTextBox__FP4Mobyb(self, 0);
        } else {
            Copy2(&state->mark, &points[state->detailIndex]);
        }
    }
    HoloMonocle_ExtraHUDElements__FP4Moby(self);
    if (showMessage) {
        HUD_FontSetColor__FUi(color);
        HUD_FontPrintCenter__FssPCc(240, 220, message);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
    }
    HUD_SetUseEncodedTextColorTo__Fb(1);
}
