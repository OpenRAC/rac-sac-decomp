/* ThermOpticGlasses_ScreenColorDetails__FP4Moby -- 3504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the read-outs of the thermo-optic glasses over the picture: moving scan lines, a blinking
 * message, ten random numbers that fill up one after the other, a compass with its heading, a
 * scale for the pitch, and the place of the player as two angles. The retail code also asks a
 * second time whether a mark of the pitch scale is a multiple of 20 after it found that it is not.
 *
 * The distance of a move, the limits of an angle and the values of an interpolation are taken by
 * reference, as other small helpers of the game take them. No instruction is left of this; what
 * shows it is the order of the saved values on the stack.
 */

struct VEC3 {
    float x;
    float y;
    float z;
};

struct VEC4 {
    float x;
    float y;
    float z;
    float w;
};

struct MATRIX4 {
    VEC4 row[4];
};

struct GlassesState {
    char pad_00[0x1C];
    float detailTime;                       /* 0x1C */
    char pad_20[0xC];
    unsigned char message;                  /* 0x2C */
    char pad_2D[3];
    int numbers[10];                        /* 0x30 */
    int scanLine[3];                        /* 0x58 */
};

struct Moby {
    char pad_00[0x58];
    GlassesState *state;                    /* 0x58 */
    char pad_5C[0x14];
    float time;                             /* 0x70 */
};

struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
};

struct SOUND_ASSET_HANDLE {
    int bank;
    int sound;
};

struct HUD_BoundingBox16 {
    int left;                               /* 0x0 */
    int top;                                /* 0x4 */
    int right;                              /* 0x8 */
    int bottom;                             /* 0xC */
};

extern "C" {
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern int G_levelId;
extern const int D_L01_002ADF00[];
extern const SOUND_ASSET_HANDLE D_L01_003B0DA0;
extern const char D_L01_002A9D20[];
extern const char D_L01_002A9D28[];
extern const char D_L01_002A9D30[];
extern const char D_L01_002A9D38[];
extern int rand(void);
extern float atanf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern float fabsf(float x);
extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern void HUD_FontSetColor__FUi(unsigned int color);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, unsigned char b);
extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int sound, float pitch, float volume, float pan);
extern void VEC_DirToYawPitch__FPfT0PC4VEC3(float *yaw, float *pitch, const VEC3 *dir);
}

static inline void DrawBox(const HUD_BoundingBox16 &box, unsigned int color)
{
    HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, color);
}

static inline void Offset(HUD_BoundingBox16 &box, const int &x, const int &y)
{
    box.left += x;
    box.right += x;
    box.top += y;
    box.bottom += y;
}

/* Brings a value that left the range by less than its length back into it. */
static inline void WrapInt(int &value, const int &low, const int &high)
{
    if (value < low)
        value = high - (low - value);
    else if (value > high)
        value = value - high + low;
}

static inline int IsMultiple(unsigned int value, unsigned int step)
{
    return value % step == 0;
}

static inline int Interpolate(const int &from, const int &to, const float &part)
{
    return (int)((to - from) * part) + from;
}

/* The matrix of the camera, once it was computed. */
static inline const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

extern "C" void ThermOpticGlasses_ScreenColorDetails__FP4Moby(Moby *self)
{
    GlassesState *state = self->state;
    unsigned int color = 0xFFFFFFFF;
    unsigned int i;
    unsigned int slot;
    unsigned int shown;
    char number[0x80];
    HUD_BoundingBox16 line;
    HUD_BoundingBox16 frame;
    HUD_BoundingBox16 mark;
    char text[16];
    HUD_BoundingBox16 pointer;
    char heading[16];
    HUD_BoundingBox16 scale;
    HUD_BoundingBox16 end;
    HUD_BoundingBox16 tick;
    char value[16];
    HUD_BoundingBox16 label;
    char angle[16];
    float longitude;
    float latitude;
    const VEC3 *pos;

    state->detailTime += 1.0f;
    if (((unsigned int)self->time & 1) == 0)
        color = 0xAADDDDFF;
    HUD_FontSetColor__FUi(color);

    for (i = 0; i < 3; i++) {
        state->scanLine[i] += 2;
        if (state->scanLine[i] > 272)
            state->scanLine[i] = rand() % 200 - 200;
        if (state->scanLine[i] >= 0)
            HUD_DrawRectangleSimpleArea__FssssUi(0, state->scanLine[i], 480, state->scanLine[i] + 3, 0x662211FF);
    }

    if (((unsigned int)(state->detailTime * (1.0f / 25.0f) * 4.0f) + 1) % 3 != 0)
        HUD_FontPrintRightScaled__FssPCcff(443, 32, GetStr__Fi(D_L01_002ADF00[state->message]), 0.75f, 0.75f);

    if (state->detailTime > 125.0f) {
        state->message++;
        if (state->message >= 8)
            state->message = 0;
        for (slot = 0; slot < 10; slot++)
            state->numbers[slot] = rand() % 8000;
        state->detailTime = 0.0f;
    }

    for (shown = 0; shown < 10 && !(state->detailTime < shown * 7); shown++) {
        sprintf(number, D_L01_002A9D20, state->numbers[shown]);
        HUD_FontPrintLeftScaled__FssPCcff(shown & 1 ? 410 : 360, (shown / 2 + 1) * 10 + 32, number, 0.75f, 0.75f);
    }
    if (state->detailTime < 70.0f && (unsigned int)state->detailTime % 7 == 0) {
        unsigned int sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0DA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);

        SOUND_SetUserPitchVolumePan__FUifff(sound, 1.0f, SOUND_GetVolume__FUi(sound), 0.0f);
    }

    pos = &g_pActivePlayer->pos;
    longitude = atanf(pos->z / pos->x);
    latitude = atanf(pos->z / (sqrtf(pos->x * pos->x + pos->z * pos->z) * -1.7182817f));

    {
        float yaw;
        float pitch;
        int elevation;
        int degrees;
        unsigned int offset;
        float x;
        float unit;
        int row;
        int height;
        float minutes;
        float seconds;

        line.left = 190;
        line.right = 290;
        line.top = 45;
        line.bottom = 46;
        DrawBox(line, color);
        frame.top = 44;
        frame.left = line.left - 3;
        frame.right = line.left;
        frame.bottom = 47;
        DrawBox(frame, color);
        frame.left = line.right;
        frame.right = line.right + 3;
        DrawBox(frame, color);

        VEC_DirToYawPitch__FPfT0PC4VEC3(&yaw, &pitch, (const VEC3 *)&GetCameraMatrix()->row[2]);
        yaw = (yaw + 3.1415927f) * 180.0f / 3.1415927f;
        elevation = (int)(pitch * 180.0f / 3.1415927f);
        degrees = (int)(yaw - 50.0f);
        WrapInt(degrees, 0, 360);
        offset = 10 - (unsigned int)degrees % 10;
        HUD_FontSetColor__FUi(0xFF2211FF);
        degrees += offset;
        for (x = line.left + offset; x < line.right; x += 10.0f) {
            mark.left = (int)x;
            mark.right = (int)(x + 1.0f);
            if (IsMultiple(degrees, 30)) {
                mark.top = 38;
                mark.bottom = 52;
                sprintf(text, D_L01_002A9D28, degrees);
                HUD_FontPrintCenterScaled__FssPCcff(mark.left, 62, text, 0.75f, 0.75f);
            } else {
                int length = (unsigned int)degrees % 20 ? 3 : 5;

                mark.top = 45 - length;
                mark.bottom = length + 45;
            }
            DrawBox(mark, color);
            degrees += 10;
            WrapInt(degrees, 0, 360);
        }
        HUD_FontSetColor__FUi(color);

        mark.left = 222;
        mark.right = 258;
        mark.top = 54;
        mark.bottom = 69;
        DrawBox(mark, 0xFF110099);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&mark, color);
        Offset(mark, 1, 1);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&mark, color);
        pointer.left = 239;
        pointer.right = 241;
        pointer.top = 45;
        pointer.bottom = 54;
        DrawBox(pointer, color);
        sprintf(heading, D_L01_002A9D28, (unsigned int)yaw);
        HUD_FontPrintCenterScaled__FssPCcff(240, 66, heading, 0.9f, 0.9f);

        scale.left = 40;
        scale.right = 41;
        scale.top = 69;
        scale.bottom = 203;
        DrawBox(scale, color);
        end.left = scale.left - 1;
        end.right = scale.left + 2;
        end.top = scale.top;
        end.bottom = scale.top + 3;
        DrawBox(end, color);
        end.top = scale.bottom;
        end.bottom = scale.bottom + 3;
        DrawBox(end, color);
        HUD_FontSetColor__FUi(0xFF2211FF);
        unit = 1.0f / 140.0f;
        for (row = -60; row < 70; row += 10) {
            int y = Interpolate(scale.top, scale.bottom, (row + 70) * unit);
            unsigned int size;

            tick.top = y;
            tick.bottom = y + 1;
            size = (unsigned int)fabsf(row);
            if (IsMultiple(size, 20)) {
                tick.left = 33;
                tick.right = 47;
                sprintf(value, D_L01_002A9D28, -row);
                HUD_FontPrintCenterScaled__FssPCcff(57, y + 4, value, 0.75f, 0.75f);
            } else {
                int length = size % 20 ? 3 : 5;

                tick.left = 40 - length;
                tick.right = length + 40;
            }
            DrawBox(tick, color);
        }
        HUD_FontSetColor__FUi(color);
        height = Interpolate(scale.top, scale.bottom, (elevation + 70) * unit);
        tick.left = 40;
        tick.right = 49;
        tick.top = height - 1;
        tick.bottom = height + 1;
        DrawBox(tick, color);

        label.left = tick.right;
        label.right = tick.right + 36;
        label.top = height - 8;
        label.bottom = height + 8;
        DrawBox(label, 0xFF110099);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&label, color);
        Offset(label, 1, 1);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&label, color);
        sprintf(angle, D_L01_002A9D28, -elevation);
        HUD_FontPrintCenterScaled__FssPCcff(68, height + 4, angle, 0.9f, 0.9f);

        tick.top = 27;
        tick.bottom = 43;
        tick.left = 58;
        tick.right = 102;
        DrawBox(tick, 0xFF110099);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&tick, color);
        Offset(tick, 1, 1);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&tick, color);
        minutes = longitude * 5.036f + ((unsigned int)(G_levelId * G_levelId) + 4.0f);
        sprintf(value, D_L01_002A9D30, fmodf(fabsf(minutes), 99.9f));
        HUD_FontPrintCenterScaled__FssPCcff(81, 39, value, 0.9f, 0.9f);
        tick.left += 52;
        tick.right += 52;
        tick.bottom -= 1;
        tick.top -= 1;
        DrawBox(tick, 0xFF110099);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&tick, color);
        Offset(tick, 1, 1);
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&tick, color);
        seconds = latitude * 5.036f + ((unsigned int)(G_levelId * G_levelId) - 12.0f);
        sprintf(value, D_L01_002A9D38, fmodf(fabsf(seconds), 99.9f));
        HUD_FontPrintCenterScaled__FssPCcff(134, 39, value, 0.9f, 0.9f);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
    }
}
