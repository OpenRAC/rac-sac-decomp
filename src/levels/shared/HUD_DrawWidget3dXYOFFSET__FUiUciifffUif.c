/* HUD_DrawWidget3dXYOFFSET__FUiUciifffUif -- 1956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a widget of the loaded HUD file, moved by a given offset: a rectangle, a reference to another
 * widget at an offset, or a list of textured and coloured meshes, with a scale,
 * a rotation, a colour and an animation time.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

#define SKIP_NAME(p) if (D_FE_000FB461) (p)++
extern int HUD_DebugWidgetId;

extern unsigned int *D_FE_000FB47C;
extern unsigned char D_FE_000FB461;
extern unsigned int *HUD_ParseBoundingBox__FPUiPiN31f(unsigned int *src, int *left, int *top, int *right, int *bottom, float time);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void func_FE_02F2E8(unsigned int *data, unsigned int *texture, unsigned int textureId, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);
extern void func_FE_02EC00(unsigned int *data, unsigned int *texture, unsigned int textureId, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);
extern void func_FE_02F980(unsigned int *data, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time, int plain);
extern void func_FE_0305C0(unsigned int *data, unsigned int count, int x, int y, int scaleX, int scaleY, int cosine, int sine, int time);

static __inline__ int FloatToFixed(float t)
{
    int i;

    if (t == 1.0f) {
        return 0x800;
    }
    if (t == 0.0f) {
        return 0;
    }
    i = (int)t;
    return ((int)((t - (float)i) * 2047.0f)) | (i << 11);
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float smooth;
    float magnitude = EeAbs(a);
    float y;

    square *= a;
    linear *= a;
    square *= magnitude;
    y = linear + square;
    smooth = 0.225f;
    y += smooth * (y * EeAbs(y) - y);
    return y;
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

static __inline__ int SignExtend12(unsigned int value)
{
    unsigned int low = value & 0xFFF;
    int result;

    if (value & 0x800) {
        result = low | 0xFFFFF000;
    } else {
        result = low;
    }
    return result;
}

extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);

static __inline__ void DrawBox(unsigned int *data, int x, int y, unsigned int color, float time)
{
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;

    HUD_ParseBoundingBox__FPUiPiN31f(data, &left, &top, &right, &bottom, time);
    left += x;
    right += x;
    top += y;
    bottom += y;
    HUD_DrawRectangleSimpleArea__FssssUi(left, top, right, bottom, color);
}

void HUD_DrawWidget3dXYOFFSET__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time)
{
    unsigned int *data;
    unsigned int *textures;
    unsigned int count;
    unsigned int skip;
    unsigned int nWidgets;
    unsigned int hasNames;
    unsigned int type;
    int fixTime;
    int fixScaleX;
    int fixScaleY;
    int fixCos;
    int fixSin;
    unsigned int i;
    int x2, y2;

    if (!(color & 0xFF000000)) {
        return;
    }
    if (widget == 0xFFFFFFFF) {
        return;
    }
    if (D_FE_000FB47C == 0) {
        return;
    }
    data = D_FE_000FB47C;
    data++;
    hasNames = *data & 1;
    D_FE_000FB461 = hasNames;
    if (HUD_DebugWidgetId != -1) {
        widget = HUD_DebugWidgetId;
    }
    if (!(*data & 2)) {
        return;
    }
    data += 3;
    SKIP_NAME(data);
    skip = *data++;
    data += skip;
    SKIP_NAME(data);
    nWidgets = *data++;
    if (widget >= nWidgets) {
        return;
    }
    textures = data + nWidgets;
    data = (unsigned int *)data[widget];
    SKIP_NAME(textures);
    SKIP_NAME(data);
    count = *data++;
    type = count >> 29;
    if (!(count & 0x10000000)) {
        return;
    }
    count &= 0x0FFFFFFF;
    if (type == 2) {
        DrawBox(data, x, y, color, time);
        return;
    }
    if (type == 3) {
        if (D_FE_000FB461) {
            data += 2;
        }
        {
            int dx = SignExtend12(*data >> 16) + x;
            int dy = SignExtend12(*data++) + y;

            SKIP_NAME(data);
            HUD_DrawWidget3d__FUiUciifffUif(*data, mode | 1, dx, dy, scaleX, scaleY, angle, color, time);
        }
        return;
    }
    HUD_SetGuWidgetRenderState__Fv();
    fixTime = time == 0.0f ? 0 : FloatToFixed(time);
    fixScaleX = FloatToFixed(scaleX);
    fixScaleY = FloatToFixed(scaleY);
    fixCos = angle == 0.0f ? 0x800 : FloatToFixed(FastCos(angle));
    fixSin = angle == 0.0f ? 0 : FloatToFixed(FastSin(angle));
    SKIP_NAME(data);
    x2 = SignExtend12(*data >> 16) + x;
    y2 = SignExtend12(*data++) + y;
    for (i = 0; i < count; i++) {
        unsigned int size;
        unsigned int info;
        unsigned int nVerts;
        unsigned int texture;

        SKIP_NAME(data);
        size = *data++;
        SKIP_NAME(data);
        info = *data++;
        nVerts = info & 0x00FFFFFF;
        texture = (info >> 25) & 0x3F;
        if (!(info & 0x80000000)) {
            SKIP_NAME(data);
            data++;
        }
        if (texture != 0) {
            unsigned int *entry = (unsigned int *)textures[texture];
            unsigned int id;

            SKIP_NAME(entry);
            id = *entry++;
            SKIP_NAME(entry);
            if (info & 0x80000000) {
                func_FE_02EC00(data, entry, id, nVerts, x2, y2, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            } else {
                func_FE_02F2E8(data, entry, id, nVerts, x2, y2, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            }
            data += size >> 2;
        } else {
            if (info & 0x80000000) {
                func_FE_02F980(data, nVerts, x2, y2, fixScaleX, fixScaleY, fixCos, fixSin, fixTime, 0);
            } else {
                func_FE_0305C0(data, nVerts, x2, y2, fixScaleX, fixScaleY, fixCos, fixSin, fixTime);
            }
            data += size >> 2;
        }
    }
}
