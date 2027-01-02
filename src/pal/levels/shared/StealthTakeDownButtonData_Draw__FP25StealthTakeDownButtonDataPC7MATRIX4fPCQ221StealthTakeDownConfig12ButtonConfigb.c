/* StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb -- 716 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the row of buttons of a stealth take down while its time window is open:
 * pressed ones green, the next one red, the others white, all pulsing in size.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;  /* 0x34 */
    unsigned short height; /* 0x36 */
} AglTexture;

typedef struct ButtonConfig {
    float start; /* 0x0 */
    float end;   /* 0x4 */
} ButtonConfig;

typedef struct StealthTakeDownButtonData {
    unsigned char button[4];  /* 0x0 */
    float pulse;              /* 0x4 */
    unsigned char numPressed; /* 0x8 */
    unsigned char finished;   /* 0x9 */
    unsigned char growing;    /* 0xA */
    signed char numShown;     /* 0xB */
    signed char showDelay;    /* 0xC */
} StealthTakeDownButtonData;

typedef struct ButtonInfo {
    int unk_0;
    unsigned int texture; /* 0x4 */
} ButtonInfo;

extern ButtonInfo D_L01_002AE988[];

extern AglTexture *GetParticelTextureID__14DrawObjManagerUi(unsigned int id);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void HUDTIMERBAR_Refresh__FfUc(float fraction, unsigned char id);

static __inline__ float PulsedSize(float size, float scale, float pulse)
{
    return (scale + pulse) * size;
}

void StealthTakeDownButtonData_Draw__FP25StealthTakeDownButtonDataPC7MATRIX4fPCQ221StealthTakeDownConfig12ButtonConfigb(
    StealthTakeDownButtonData *self, const MATRIX4 *matrix, float time, const ButtonConfig *config, int showTimer)
{
    int count;
    int i;
    int x;
    int y;
    float size;
    float fraction;

    if (self->finished || time < config->start || time > config->end - 0.0f)
        return;

    if (self->numShown < 4) {
        if (--self->showDelay <= 0) {
            self->numShown++;
            self->showDelay = 4;
        }
    }

    count = self->numShown;
    fraction = (time - config->start) / (config->end - 0.0f - config->start);
    size = PulsedSize(16.0f, 1.0f, self->pulse);
    if (showTimer && self->numPressed < 4)
        HUDTIMERBAR_Refresh__FfUc(1.0f - fraction, 2);

    x = 129;
    y = 140;
    for (i = 0; i < count; i++) {
        unsigned int color = 0xFF00FF00;
        ButtonInfo *info = &D_L01_002AE988[self->button[i]];
        unsigned short width = GetParticelTextureID__14DrawObjManagerUi(info->texture)->width;
        unsigned short height = GetParticelTextureID__14DrawObjManagerUi(info->texture)->height;

        if (i >= self->numPressed) {
            color = 0xFFFFFFFF;
            if (i == self->numPressed)
                color = 0xFF0000FF;
        }
        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
            GetParticelTextureID__14DrawObjManagerUi(info->texture),
            x - size, y - size, x + size, y + size,
            0, 0, width, height, color);
        x += 74;
    }

    if (self->growing) {
        self->pulse += 1.0f / 6.0f;
        if (self->pulse >= 1.0f) {
            self->growing = 0;
            self->pulse = 2.0f - self->pulse;
        }
    } else {
        self->pulse -= 1.0f / 6.0f;
        if (self->pulse <= 0.0f) {
            self->growing = 1;
            self->pulse = -self->pulse;
        }
    }
}
