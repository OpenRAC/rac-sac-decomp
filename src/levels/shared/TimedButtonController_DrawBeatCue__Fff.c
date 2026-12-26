/* TimedButtonController_DrawBeatCue__Fff -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cue that pulses with the beat of the song, at the given distance
 * along the beat track.
 */

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;       /* 0x34 */
    unsigned short height;      /* 0x36 */
} AglTexture;

extern float cosf(float x);
extern int TimedButtonController_GetCurrentSegmentId__Fv(void);
extern AglTexture *GetParticelTextureID__14DrawObjManagerUi(unsigned int id);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short left, short top, short right, short bottom,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

void TimedButtonController_DrawBeatCue__Fff(float beat, float distance)
{
    float phase = beat - (int)beat;
    unsigned int texture = TimedButtonController_GetCurrentSegmentId__Fv() == 1 ? 16 : 15;
    unsigned short width = GetParticelTextureID__14DrawObjManagerUi(texture)->width;
    unsigned short height = GetParticelTextureID__14DrawObjManagerUi(texture)->height;
    int x = distance * 6.0f;
    float scale = 1.0f - cosf(phase * 6.2831855f) * 0.1f;
    int halfWidth = scale * 16.0f;
    int halfHeight = scale * 38.0f;
    unsigned int color = COLOR_Lerp__FUiUif(0xFFFFFFFF, 0xFFFFFFFF, phase);

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetParticelTextureID__14DrawObjManagerUi(texture),
        x - halfWidth, 234 - halfHeight, x + halfWidth, 234 + halfHeight, 0, 0, width, height, color);
}
