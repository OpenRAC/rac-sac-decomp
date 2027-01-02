/* HoloMonocle_ExtraHUDElements__FP4Moby -- 6700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the panels of the holo monocle: the target picture with its static, the
 * scan lines and the turning rings, the texts about the scanned enemy that are
 * typed out letter by letter, its health bar and the line to the selected detail.
 * A sound plays while any of the texts is still being typed.
 * The height of the last panel is asked for but not used, the centers of the panels are
 * asked for again for values already computed, and the addresses of the
 * enemy record and of its picture are tested although they point into tables.
 * The European release makes the margins of one text window smaller.
 */

typedef struct AglTexture AglTexture;
typedef struct DrawObj DrawObj;
typedef struct SoundHandle SoundHandle;

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;           /* 0x00 */
    short marginX, marginY;                 /* 0x10 */
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;               /* 0x39 */
    char pad_3A[0x1A];
} tFontPrintWindowData;

typedef struct MobyDef {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyDef;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *instances;                 /* 0x0C */
    MobyDef *def;                           /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
    char pad_5C[0x24];
} Moby;

typedef struct EnemyVariant {
    unsigned int id;                        /* 0x00 */
    int unk_04;
} EnemyVariant;

typedef struct EnemyDetail {
    int textId;                             /* 0x00 */
    char pad_04[0x20];
} EnemyDetail;

typedef struct MonocleEnemyInfo {
    EnemyVariant variants[4];               /* 0x000 */
    char pad_20[0x44];
    EnemyDetail details[7];                 /* 0x064 */
    char pad_160[0xC];
    int firstNameId;                        /* 0x16C */
    int lastNameId;                         /* 0x170 */
    int textId_174;
    int textId_178;
    int textId_17C;
} MonocleEnemyInfo;

typedef struct EnemyPicture {
    unsigned int hash;                      /* 0x00 */
    int unk_04;
} EnemyPicture;

typedef struct RingPos {
    int x, y;
} RingPos;

typedef struct HoloMonocleState {
    char pad_00[0xC];
    Moby *target;                           /* 0x0C */
    char pad_10[0x74];
    int detailIndex;                        /* 0x84 */
    float markX;                            /* 0x88 */
    float markY;                            /* 0x8C */
    unsigned int detailChars;               /* 0x90 */
    float lineProgress;                     /* 0x94 */
    char pad_98[8];
    unsigned int chars;                     /* 0xA0 */
    char pad_A4[8];
    int scanY[6];                           /* 0xAC */
    float scanSpeed[6];                     /* 0xC4 */
    float pictureFade;                      /* 0xDC */
    float ringAngle;                        /* 0xE0 */
    int unk_E4;
    int enemy;                              /* 0xE8 */
    int variant;                            /* 0xEC */
    char pad_F0[0x14];
    int lastCheckInfo;                      /* 0x104 */
} HoloMonocleState;

extern MonocleEnemyInfo D_L01_003ACEB8[];
extern EnemyPicture D_L01_0026BD68[][4];
extern const int D_L01_002AC4B8[];
extern const RingPos D_L01_002AC4E8[];
extern tFontPrintWindowData D_L01_003B1E10;
extern tFontPrintWindowData D_L01_003B1EC0;
extern tFontPrintWindowData D_L01_003B1E68;
extern tFontPrintWindowData D_L01_003B1DB8;
extern tFontPrintWindowData D_L01_003B1D60;
extern SoundHandle D_L01_003AFEE0;
extern int G_levelId;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int hash);
extern int TEXMGR_GetWidth__FP10AglTexture(AglTexture *texture);
extern int TEXMGR_GetHeight__FP10AglTexture(AglTexture *texture);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(AglTexture *texture, short x, short y, unsigned short w, unsigned short h, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif(AglTexture *texture, short x, short y, unsigned short w, unsigned short h, float scaleX, float scaleY, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3, float angle);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawRectangleOutline__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern char *GetStr__Fi(int id);
extern unsigned int strlen(const char *s);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern int rand(void);
extern float floorf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

#define HUD_COLOR 0xFFFFD148
#define PI2 6.2831855f

static __inline__ int RandomBelow(int n)
{
    return n != 0 ? rand() % n : 0;
}

static __inline__ void Subtract(unsigned short *value, const unsigned short *amount)
{
    *value -= *amount;
}

static __inline__ void WrapCoordinate(unsigned short *value, const unsigned short *size)
{
    if (*value > *size)
        Subtract(value, size);
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / PI2) + 0.5f) * PI2;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int Lerp(const unsigned int *a, const unsigned int *b, const float *t)
{
    float amount = *t;

    return (unsigned int)((*b - *a) * amount) + *a;
}

#define BOX_LEFT(b) (GetCenterX__17HUD_BoundingBox16(b) - (GetWidth__17HUD_BoundingBox16(b) >> 1))
#define BOX_TOP(b) (GetCenterY__17HUD_BoundingBox16(b) - (GetHeight__17HUD_BoundingBox16(b) >> 1))
#define BOX_RIGHT(b) (GetCenterX__17HUD_BoundingBox16(b) + (GetWidth__17HUD_BoundingBox16(b) >> 1))

static __inline__ void Add(float *value, float step)
{
    *value += step;
}

static __inline__ float ToFloat(unsigned int n)
{
    return n;
}

void HoloMonocle_ExtraHUDElements__FP4Moby(Moby *moby)
{
    HoloMonocleState *state = moby->state;
    MonocleEnemyInfo *info = &D_L01_003ACEB8[state->enemy];
    EnemyPicture *picture = &D_L01_0026BD68[state->enemy][state->variant];
    HUD_BoundingBox16 box;
    unsigned int i;

    if (state->target != 0 && info != 0 && state->lastCheckInfo == 0) {
        state->pictureFade += 0.2f;
        if (state->pictureFade > 1.0f)
            state->pictureFade = 1.0f;
    } else {
        state->pictureFade -= 0.2f;
        if (state->pictureFade < 0.0f)
            state->pictureFade = 0.0f;
    }

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3A, &box, 0.0f);
    if (state->pictureFade < 1.0f) {
        unsigned short width, height;
        unsigned short u, v, right, bottom;
        int flipX, flipY;
        unsigned short x0, y0, x1, y1;

        width = TEXMGR_GetWidth__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(0x43774995));
        height = TEXMGR_GetHeight__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(0x43774995));
        u = RandomBelow(width >> 1);
        v = RandomBelow(height >> 1);
        right = u + width;
        bottom = v + height;
        WrapCoordinate(&right, &width);
        if (bottom > height)
            Subtract(&bottom, &height);
        flipY = rand() & 1;
        flipX = rand() & 1;
        y0 = flipY ? box.top : box.bottom;
        y1 = flipY ? box.bottom : box.top;
        x0 = flipX ? box.left : box.right;
        x1 = flipX ? box.right : box.left;
        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetTextureIDUseTxtName__14DrawObjManagerUi(0x43774995),
            x0, y0, x1, y1, u, v, right, bottom, 0x33FFFFFF);
    }
    if (state->pictureFade != 0.0f && state->target != 0 && picture != 0) {
        unsigned short textureWidth = TEXMGR_GetWidth__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(picture->hash));
        unsigned short textureHeight = TEXMGR_GetHeight__FP10AglTexture(GetTextureIDUseTxtName__14DrawObjManagerUi(picture->hash));
        unsigned int height = box.bottom - box.top;
        unsigned int minHeight = 1;
        unsigned int width = box.right - box.left;
        unsigned int shown = Lerp(&minHeight, &height, &state->pictureFade);
        int x = (width >> 1) + box.left;
        int y = (height >> 1) + box.top;

        HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(GetTextureIDUseTxtName__14DrawObjManagerUi(picture->hash),
            x, y, width, shown, 0, 0, textureWidth, textureHeight, 0xFFFFFFFF);
    }

    for (i = 0; i < 6; i++) {
        state->scanY[i] += (int)state->scanSpeed[i];
        if (state->scanY[i] > box.bottom) {
            state->scanY[i] = box.top - RandomBelow(GetHeight__17HUD_BoundingBox16(&box));
            state->scanSpeed[i] = RandomBelow(2) + 1;
        }
        if (state->scanY[i] >= box.top)
            HUD_DrawRectangleSimpleArea__FssssUi(box.left, state->scanY[i], box.right, state->scanY[i] + 2, 0x33FFD148);
    }

    state->ringAngle = WrapAngle(state->ringAngle + 0.1f);
    for (i = 0; i < 12; i++) {
        int size = D_L01_002AC4B8[i];
        float angle = (i & 1) ? state->ringAngle : WrapAngle(PI2 - state->ringAngle);

        HUD_DrawTexture__FP10AglTexturessUsUsffUiUiUiUif(GetTextureIDUseTxtName__14DrawObjManagerUi(0xFF4C7FA8),
            D_L01_002AC4E8[i].x, D_L01_002AC4E8[i].y, size, size, 1.0f, 1.0f,
            HUD_COLOR, HUD_COLOR, HUD_COLOR, HUD_COLOR, angle);
    }

    {
        HUD_BoundingBox16 panel;
        char text[256];
        int typing = 0;

        HUD_DrawRectangleOutline__FssssUi(box.left, box.top, box.right, box.bottom, HUD_COLOR);
        HUD_DrawRectangleOutline__FssssUi(box.left + 1, box.top + 1, box.right - 1, box.bottom - 1, HUD_COLOR);

        /* Name. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x39, &panel, 0.0f);
        {
            float x = ToFloat(BOX_LEFT(&panel) + 4);
            float y = ToFloat(BOX_TOP(&panel) + 11);
            float bottom = (unsigned int)(BOX_TOP(&panel) + 15);
            float scale = 0.75f;

            HUD_DrawRectangleSimpleArea__FssssUi(BOX_LEFT(&panel), BOX_TOP(&panel), BOX_RIGHT(&panel), bottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B5E), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->target != 0 && info != 0) {
                unsigned int index = state->target - state->target->type->instances;
                char *str = GetStr__Fi(index % (info->lastNameId - info->firstNameId + 1) + info->firstNameId);
                unsigned int wanted = state->chars + 2;
                unsigned int limit = 0xFF;
                unsigned int count = *Min(&wanted, &limit);

                typing = count < strlen(str) + 2;
                strncpy(text, str, count);
                text[count - 1] = 0;
                text[count] = 0;
                D_L01_003B1E10.text = text;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&D_L01_003B1E10, scale, scale);
            }
        }
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);

        /* First line about the enemy. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x35, &panel, 0.0f);
        {
            float x = ToFloat(BOX_LEFT(&panel) + 4);
            float y = ToFloat(BOX_TOP(&panel) + 11);
            float bottom = (unsigned int)(BOX_TOP(&panel) + 15);
            float scale = 0.75f;

            HUD_DrawRectangleSimpleArea__FssssUi(BOX_LEFT(&panel), BOX_TOP(&panel), BOX_RIGHT(&panel), bottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B5F), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->target != 0 && info != 0 && state->chars > 5) {
                char *str = GetStr__Fi(info->textId_174);
                unsigned int wanted = state->chars - 3;
                unsigned int limit = 0xFF;
                unsigned int count = *Min(&wanted, &limit);

                if (count < strlen(str) + 2)
                    typing = 1;
                strncpy(text, str, count);
                text[count - 1] = 0;
                text[count] = 0;
                D_L01_003B1EC0.text = text;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&D_L01_003B1EC0, scale, scale);
            }
        }
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);

        /* Description. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3B, &panel, 0.0f);
        {
            float x = ToFloat(BOX_LEFT(&panel) + 4);
            float y = ToFloat(BOX_TOP(&panel) + 11);
            float bottom = (unsigned int)(BOX_TOP(&panel) + 15);
            float scale = 0.75f;

            HUD_DrawRectangleSimpleArea__FssssUi(BOX_LEFT(&panel), BOX_TOP(&panel), BOX_RIGHT(&panel), bottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B60), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->target != 0 && info != 0 && state->chars > 10) {
                char *str;
                unsigned int wanted;
                unsigned int limit;
                unsigned int count;

                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003B1E68,
                    GetCenterX__17HUD_BoundingBox16(&panel), GetCenterY__17HUD_BoundingBox16(&panel) + 5,
                    GetWidth__17HUD_BoundingBox16(&panel), GetHeight__17HUD_BoundingBox16(&panel) - 10, 0x40602020);
                D_L01_003B1E68.top += 2;
                D_L01_003B1E68.bottom -= 2;
                D_L01_003B1E68.marginX = 2;
                D_L01_003B1E68.marginY = 0;
                D_L01_003B1E68.flags |= 0x840;
                D_L01_003B1E68.autoScroll = 0;
                str = GetStr__Fi(info->textId_178);
                wanted = state->chars - 8;
                limit = 0xFF;
                count = *Min(&wanted, &limit);
                if (count < strlen(str) + 2)
                    typing = 1;
                strncpy(text, str, count);
                text[count - 1] = 0;
                text[count] = 0;
                D_L01_003B1E68.text = text;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&D_L01_003B1E68, scale, scale);
            }
        }
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);

        /* Last line about the enemy. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x37, &panel, 0.0f);
        {
            float x = ToFloat(BOX_LEFT(&panel) + 4);
            float y = ToFloat(BOX_TOP(&panel) + 11);
            float bottom = (unsigned int)(BOX_TOP(&panel) + 15);
            float scale = 0.75f;

            HUD_DrawRectangleSimpleArea__FssssUi(BOX_LEFT(&panel), BOX_TOP(&panel), BOX_RIGHT(&panel), bottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B61), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->target != 0 && info != 0 && state->chars > 15) {
                char *str = GetStr__Fi(info->textId_17C);
                unsigned int wanted = state->chars - 13;
                unsigned int limit = 0xFF;
                unsigned int count = *Min(&wanted, &limit);

                if (count < strlen(str) + 2)
                    typing = 1;
                strncpy(text, str, count);
                text[count - 1] = 0;
                text[count] = 0;
                D_L01_003B1DB8.text = text;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&D_L01_003B1DB8, scale, scale);
            }
        }
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);

        /* Health. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x38, &panel, 0.0f);
        {
            unsigned int halfWidth = (unsigned int)GetWidth__17HUD_BoundingBox16(&panel) >> 1;
            unsigned int halfHeight = (unsigned int)GetHeight__17HUD_BoundingBox16(&panel) >> 1;
            unsigned int x = GetCenterX__17HUD_BoundingBox16(&panel) - halfWidth + 4;
            unsigned int y = GetCenterY__17HUD_BoundingBox16(&panel) - halfHeight + 11;
            unsigned int titleTop = GetCenterY__17HUD_BoundingBox16(&panel) - halfHeight;
            unsigned int titleBottom = titleTop + 15;
            unsigned int left = GetCenterX__17HUD_BoundingBox16(&panel) - halfWidth;
            unsigned int top = GetCenterY__17HUD_BoundingBox16(&panel) - halfHeight;
            unsigned int right = GetCenterX__17HUD_BoundingBox16(&panel) + halfWidth;
            unsigned int bottom = GetCenterY__17HUD_BoundingBox16(&panel) + halfHeight;

            HUD_DrawRectangleSimpleArea__FssssUi(left, top, right, titleBottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B63), 0.75f, 0.75f);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->target != 0 && info != 0) {
                float *health = 0;

                if (state->target->type->def->flags & 0x4000)
                    health = state->target->state;
                if (health != 0) {
                    unsigned int enemy = info->variants[state->variant].id;
                    float maxHealth = ENEMYSTATS_GetHealth__FUiUib(enemy, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                    if (maxHealth > 0.0f) {
                        float current = *health;
                        float part;
                        unsigned int barLeft, barTop, barRight, barBottom, filled;

                        if (current < 0.0f)
                            current = 0.0f;
                        part = current / maxHealth;
                        barBottom = bottom - 5;
                        barLeft = left + 5;
                        barTop = titleTop + 20;
                        barRight = right - 5;
                        filled = barLeft + (barRight - barLeft) * part;
                        HUD_DrawRectangleOutline__FssssUi(barLeft, barTop, barRight, barBottom, 0xFF48D1FF);
                        HUD_DrawRectangleSimpleArea__FssssUi(barLeft, barTop, filled, barBottom, 0x9948D1FF);
                    }
                }
            }
        }
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);

        /* Selected detail. */
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x36, &panel, 0.0f);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&panel, HUD_COLOR);
        {
            float x = ToFloat(BOX_LEFT(&panel) + 4);
            float y = ToFloat(BOX_TOP(&panel) + 11);
            float bottom = (unsigned int)(BOX_TOP(&panel) + 15);
            float scale = 0.75f;

            HUD_DrawRectangleSimpleArea__FssssUi(BOX_LEFT(&panel), BOX_TOP(&panel), BOX_RIGHT(&panel), bottom, 0x3DFFD148);
            HUD_FontSetColor__FUi(0xFFFFFFCC);
            HUD_FontPrintLeftScaled__FssPCcff(x, y, GetStr__Fi(0x1B64), scale, scale);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (state->detailIndex != -1) {
                unsigned int centerX = GetCenterX__17HUD_BoundingBox16(&panel);
                unsigned int width = GetWidth__17HUD_BoundingBox16(&panel);
                unsigned int lineY = GetCenterY__17HUD_BoundingBox16(&panel) + 5;
                char *str;
                unsigned int wanted, limit, count;
                unsigned int left, middle, start, end, stop;
                short lineEnd;
                float rest;

                GetHeight__17HUD_BoundingBox16(&panel);
                str = GetStr__Fi(info->details[state->detailIndex].textId);
                wanted = state->detailChars + 2;
                limit = 0xFF;
                count = *Min(&wanted, &limit);
                if (count < strlen(str) + 2)
                    typing = 1;
                strncpy(text, str, count);
                text[count - 1] = 0;
                text[count] = 0;
                D_L01_003B1D60.text = text;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&D_L01_003B1D60, scale, scale);

                left = centerX - (width >> 1);
                middle = (left - state->markX) * 0.5f + state->markX;
                Add(&state->lineProgress, 0.1f);
                if (state->lineProgress >= 1.0f) {
                    HUD_DrawRectangleSimpleArea__FssssUi(middle, state->markY, middle + 1, lineY + 1, HUD_COLOR);
                    state->lineProgress = 1.0f;
                }
                start = (unsigned int)state->markX + 1;
                end = middle + 1;
                lineEnd = Lerp(&start, &end, &state->lineProgress);
                HUD_DrawRectangleSimpleArea__FssssUi(state->markX, state->markY, lineEnd, state->markY + 1.0f, HUD_COLOR);
                stop = left + 1;
                rest = 1.0f - state->lineProgress;
                lineEnd = Lerp(&middle, &stop, &rest);
                HUD_DrawRectangleSimpleArea__FssssUi(lineEnd, lineY, left + 1, lineY + 1, HUD_COLOR);
            }
        }
        if (typing)
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003AFEE0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
