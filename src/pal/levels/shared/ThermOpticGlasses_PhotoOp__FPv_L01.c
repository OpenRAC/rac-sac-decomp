/* ThermOpticGlasses_PhotoOp__FPv -- 3344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the picture-taking view of the thermo-optic glasses.
 * While the player looks through the glasses, this searches the level for the
 * first target that is close enough, faces the player, is not hidden behind
 * anything and is on the screen. A cross hair and a blinking frame are drawn on
 * that target, with a hint and two sounds, and pressing the button takes the
 * picture. The next states print the "please wait" text with a level meter, then
 * the title and the description of what was photographed.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1000];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[2];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct GlassesState {
    int w00;
    struct Moby *target;                    /* 0x04 */
    char pad_08[8];
    float shutter;                          /* 0x10 */
    int shutterOn;                          /* 0x14 */
    float shades;                           /* 0x18 */
    char pad_1C[4];
    unsigned char frameSound;               /* 0x20 */
    unsigned char lockSound;                /* 0x21 */
    char pad_22[0xB];
    unsigned char newPicture;               /* 0x2D */
    char pad_2E[0x3A];
    float level[4][4];                      /* 0x68 */
} GlassesState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;
    char pad_40[5];
    unsigned char state;                    /* 0x45 */
    char pad_46[0x12];
    GlassesState *vars;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float time;                             /* 0x70 */
    char pad_74[0xC];
} Moby;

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

extern PLAYER *g_pActivePlayer;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;             /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *vars; } GlobalVarsRef;
extern GlobalVarsRef pGV;
extern Moby *D_L01_0026CAEC;
extern Moby *D_L01_0026CAF0;

typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX, centerY, centerZ;        /* 0xC0 */
    float limitX, limitY;                   /* 0xCC */
    float scaleX, scaleY;                   /* 0xD4 */
} DRAW_RenderContext;

typedef struct CollSurfaceInfo { int words[8]; } CollSurfaceInfo;
typedef struct PrintWrapDesc { int words[16]; } PrintWrapDesc;
typedef struct Box { int left, top, right, bottom; } Box;
typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;           /* 0x00 */
    short marginX, marginY;                 /* 0x10 */
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x15];
    unsigned char scrolling;                /* 0x39 */
} tFontPrintWindowData;

extern const VEC4 D_L01_002ADEB0;
extern const SOUND_ASSET_HANDLE D_L01_003B0DA0;
extern const SOUND_ASSET_HANDLE D_L01_003B0DA8;
extern const SOUND_ASSET_HANDLE D_L01_003B0DB0;
extern tFontPrintWindowData D_L01_003B2920;
extern tFontPrintWindowData D_L01_003B2978;
typedef struct TextRef { const char *text; } TextRef;
extern TextRef D_L01_0026CAE0;
extern TextRef D_L01_0026CAE4;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern void ThermOpticGlasses_ScreenColorDetails__FP4Moby(Moby *moby);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int ThermOpticGlasses_CanCapture__FP4MobyT0iiii(Moby *moby, Moby *target, int left, int top, int right, int bottom);
extern int ThermOpticTarget_IsActive__FP4Moby(Moby *target);
extern int ThermOpticTarget_GetTitleID__FP4Moby(Moby *target);
extern int ThermOpticTarget_GetDescID__FP4Moby(Moby *target);
extern void ThermOpticTarget_Capture__FP4Moby(Moby *target);
extern void HUD_DrawRectangleOutline__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short left, short top, short right, short bottom, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int hash);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, const char *text);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short left, short top, short right, short bottom, unsigned int color);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern const char *GetStr__Fi(int id);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, unsigned char b);
extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int sound, float pitch, float volume, float pan);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void ThermOpticGlasses_DrawShadesFrame__Ff(float amount);
extern void ThermOpticGlasses_DrawShutterHUD__Ff(float amount);

#define TEXT(id) GetStr__Fi(id)

static __inline__ void DrawBox(const Box *box, unsigned int color)
{
    HUD_DrawRectangleSimpleArea__FssssUi(box->left, box->top, box->right, box->bottom, color);
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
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

/* Gives the direction of a vector and returns its length. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float length;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
        return 0.0f;
    }
    length = sqrtf(lengthSquared);
    Scale(out, v, 1.0f / length);
    return length;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b > *a ? b : a;
}

static __inline__ void SetHudFlag(DrawObjManager *mgr, int on)
{
    mgr->vignette = on;
}

static __inline__ int HitsSomething(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, const PLAYER *player)
{
    *hit = 0.0f;
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(hit, info, from, dir, length, 40, 0, player->moby, 0, 0);
}

void ThermOpticGlasses_PhotoOp__FPv(Moby *moby)
{
    PLAYER *player = g_pActivePlayer;
    GlassesState *vars = moby->vars;
    unsigned int color = 0xFFFFFFFF;
    int active;

    SetHudFlag(_14DrawObjManager$s_singletonInstance.instance, 1);
    active = FIRSTPERSON_IsActive__FP6PLAYER(player);
    if (((unsigned int)moby->time & 1) == 0)
        color = 0xAADDDDFF;
    if (active) {
        if (moby->state == 0) {
            /* Looks for a target in the view, marks it and takes the picture. */
            {
                VEC4 eye;
                VEC4 aim;
                float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
                float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
                Moby *target;

                aim = PLAYER_GetAimMatrix__FP6PLAYER(player)->row[2];
                if (player->cameraMoving)
                    AddScaled((VEC3 *)&eye, &player->cameraPos, &player->cameraDir, 0.02f);
                else
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&eye, moby, &D_L01_002ADEB0);
                ThermOpticGlasses_ScreenColorDetails__FP4Moby(moby);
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
                for (target = D_L01_0026CAEC; target != D_L01_0026CAF0; target++) {
                    VEC3 dir;
                    CollSurfaceInfo info;
                    float hit;
                    float length, sx, sy, w, inv, extent, px, py, extentX, extentY, cx, cy, dx, dy;
                    int left, top, right, bottom, x, y;
                    unsigned int sound;

                    if (!(target->flags & 1)) continue;
                    if (target->flags & 0x40E) continue;
                    if (DistanceSquared(&moby->pos, &target->pos) > 22500.0f) continue;
                    Sub(&dir, &target->pos, (VEC3 *)&eye);
                    length = Normalize(&dir, &dir);
                    if (length == 0.0f) continue;
                    if (dir.x * target->forward.x + dir.z * target->forward.z > 0.0f) continue;
                    if (HitsSomething(&hit, &info, (VEC3 *)&eye, &dir, length * 0.9f, player)) continue;
                    do {
                        sx = target->pos.x * m00 + target->pos.y * m10 + target->pos.z * m20 + m30;
                        sy = target->pos.x * m01 + target->pos.y * m11 + target->pos.z * m21 + m31;
                        w = target->pos.x * m03 + target->pos.y * m13 + target->pos.z * m23 + m33;
                        if (w < 0.1f) goto next;
                        inv = 1.0f / w;
                        extent = inv * 0.1f;
                        px = sx * inv;
                        py = sy * inv;
                        extentX = scaleX * extent;
                        extentY = scaleY * extent;
                        cx = centerX + px;
                        cy = centerY + py;
                        left = cx - extentX;
                        top = cy - extentY;
                        right = cx + extentX;
                        bottom = cy + extentY;
                        dx = fabsf(px) - extentX;
                        dy = fabsf(py) - extentY;
                        if (limitX < dx || limitY < dy) goto next;
                    } while (0);
                    left += 240;
                    right += 240;
                    top += 136;
                    bottom += 136;
                    if (CHEAT_IsActive__FUi(3)) {
                        int swap = left;

                        left = right;
                        right = swap;
                    }
                    if (ThermOpticGlasses_CanCapture__FP4MobyT0iiii(moby, target, left, top, right, bottom)) continue;
                    x = (right - left) / 2 + left;
                    y = (bottom - top) / 2 + top;
                    if (((unsigned int)(moby->time * (1.0f / 25.0f) * 4.0f) + 1) % 3 != 0) {
                        HUD_DrawRectangleOutline__FssssUi(185, 81, 295, 191, color);
                        if (ThermOpticTarget_IsActive__FP4Moby(target)) {
                            HUD_FontSetColor__FUi(color);
                            HUD_FontPrintCenter__FssPCc(240, 210, TEXT(8000));
                            HUD_FontSetColor__FUi(0xFFFFFFFF);
                        }
                        if (!vars->frameSound) {
                            sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B0DA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                            SOUND_SetUserPitchVolumePan__FUifff(sound, 1.0f, SOUND_GetVolume__FUi(sound), 0.0f);
                            vars->frameSound = 1;
                        }
                        if (!vars->lockSound) {
                            sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B0DB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                            SOUND_SetUserPitchVolumePan__FUifff(sound, 1.0f, SOUND_GetVolume__FUi(sound), 0.0f);
                            vars->lockSound = 1;
                        }
                    } else {
                        vars->frameSound = 0;
                        vars->lockSound = 0;
                    }
                    if (!ThermOpticTarget_IsActive__FP4Moby(target)) {
                        HUD_FontSetColor__FUi(color);
                        HUD_FontPrintCenter__FssPCc(240, 210, TEXT(ThermOpticTarget_GetTitleID__FP4Moby(target)));
                        HUD_FontSetColor__FUi(0xFFFFFFFF);
                    }
                    HUD_DrawRectangleOutline__FssssUi(190, 86, 290, 186, color);
                    {
                        unsigned short width = GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5)->width >> 1;
                        unsigned short height = GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5)->height;

                        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetTextureIDUseTxtName__14DrawObjManagerUi(0x9D20E1D5), x - 5, y - 5, x + 5, y + 5, 0, 0, width, height, color);
                    }
                    HUD_DrawRectangleSimpleArea__FssssUi(x, 86, x + 1, 186, color);
                    HUD_DrawRectangleSimpleArea__FssssUi(190, y, 290, y + 1, color);
                    if (((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) || (pGV.vars->altControls && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200))) && (player->abilities & 0x20)) {
                        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B0DA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                        vars->newPicture = ThermOpticTarget_IsActive__FP4Moby(target) ^ 1;
                        ThermOpticTarget_Capture__FP4Moby(target);
                        HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003B2920, 308, 144, 176, 205, 0x40602020);
                        D_L01_003B2920.top += 31;
                        D_L01_003B2920.bottom -= 9;
                        D_L01_003B2920.marginX = 5;
                        D_L01_003B2920.marginY = 5;
                        D_L01_003B2920.flags |= 0x840;
                        D_L01_003B2920.scrolling = 0;
                        vars->target = target;
                        D_L01_0026CAE0.text = TEXT(ThermOpticTarget_GetDescID__FP4Moby(target));
                        D_L01_0026CAE4.text = TEXT(ThermOpticTarget_GetTitleID__FP4Moby(vars->target));
                        vars->shutterOn = 1;
                    }
                    break;
                next:;
                }
            }
        } else if (moby->state == 1) {
            /* Shows the text and the level meter while the picture is sent. */
            {
                PrintWrapDesc desc;
                float highest;
                unsigned int i, row, bar;

                HUD_FontSetColor__FUi(color);
                HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&desc, 160, TEXT(8009));
                HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&desc, 150, 200, TEXT(8009));
                HUD_FontSetColor__FUi(0xFFFFFFFF);
                for (i = 0; i < 5; i++) {
                    HUD_DrawRectangleSimpleArea__FssssUi(94, 40 + i * 30, 215, 41 + i * 30, color);
                    HUD_DrawRectangleSimpleArea__FssssUi(94 + i * 30, 40, 95 + i * 30, 161, color);
                }
                highest = 0.0f;
                for (row = 0; row < 4; row++) {
                    unsigned int column;

                    for (column = 0; column < 4; column++)
                        highest = *Max(&vars->level[row][column], &highest);
                }
                bar = (23.0f - highest) / 23.0f * 120.0f + 97.0f - 1.0f;
                HUD_DrawRectangleOutline__FssssUi(94, 166, 215, 181, color);
                HUD_DrawRectangleSimpleArea__FssssUi(97, 169, bar, 179, 0xFFFFFFFF);
            }
        } else if (moby->state == 2) {
            /* Shows the title and the description of the picture. */
            {
                Box line;

                line.left = 233;
                line.right = 383;
                line.top = 71;
                line.bottom = 72;
                DrawBox(&line, color);
                HUD_DrawRectangleOutline__FssssUi(94, 40, 215, 161, color);
                HUD_DrawRectangleOutline__FssssUi(94, 166, 215, 181, color);
                HUD_DrawRectangleSimpleArea__FssssUi(97, 169, 213, 179, 0xFFFFFFFF);
                D_L01_003B2920.text = D_L01_0026CAE0.text;
                D_L01_003B2978.text = D_L01_0026CAE4.text;
                HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003B2920);
                HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003B2978);
                HUD_DrawRectangleSimpleArea__FssssUi(95, 209, 215, 231, 0xFF110099);
                HUD_DrawRectangleOutline__FssssUi(95, 209, 215, 231, color);
                HUD_FontPrintCenter__FssPCc(155, 224, TEXT(1823));
            }
        }
        ThermOpticGlasses_DrawShadesFrame__Ff(vars->shades);
        if (vars->shutterOn)
            ThermOpticGlasses_DrawShutterHUD__Ff(vars->shutter);
    }
    SetHudFlag(_14DrawObjManager$s_singletonInstance.instance, 0);
}
