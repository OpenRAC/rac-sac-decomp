/* TreeHouse_PictureFrame_Update__FP4Mobyf -- 1020 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Watches for the secret button sequence while the player stands at the picture
 * frame, drawing a pulsing card in the colour of the last press, and then plays
 * the cut camera with its help message.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct PictureFrameParams *params; /* 0x54 */
    struct PictureFrameState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct PictureFrameParams {
    Moby *camera; /* 0x00 */
} PictureFrameParams;

/* A card that spins while its size swings around a middle value. */
typedef struct PulsingCard {
    float angle; /* 0x00 */
    float angleSpeed; /* 0x04 */
    float phase; /* 0x08 */
    float phaseSpeed; /* 0x0C */
    float size; /* 0x10 */
    float amplitude; /* 0x14 */
} PulsingCard;

typedef struct PictureFrameState {
    unsigned int step; /* 0x00 */
    PulsingCard card; /* 0x04 */
    int unk_1C;
    unsigned int color; /* 0x20 */
} PictureFrameState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} PLAYER;

typedef struct CardTexture {
    int id; /* 0x00 */
} CardTexture;

extern PLAYER *g_pActivePlayer;
extern const unsigned int D_L31_00286A88[];
extern CardTexture D_L31_002FDB20;

extern float sqrtf(float x);
extern float sinf(float x);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int flags);
extern void CutCamera_Activate__FP4Moby(Moby *camera);
extern char *GetHelpStr__Fi(int idx);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *text2, char *text3, int flags);

#define PI 3.14159274f

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI) {
        angle -= 2.0f * PI;
    } else if (angle < -PI) {
        angle += 2.0f * PI;
    }
    return angle;
}

static __inline__ void DrawCard(const PulsingCard *card, const VEC3 *pos, unsigned int material, unsigned int color)
{
    float size = card->size + card->amplitude * sinf(card->phase);

    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, material, size, size, color, card->angle, 0);
}

static __inline__ void UpdateCard(PulsingCard *card)
{
    card->angle = WrapAngle(card->angle + card->angleSpeed);
    card->phase = WrapAngle(card->phase + card->phaseSpeed);
}

void TreeHouse_PictureFrame_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PictureFrameParams *params = self->params;
    PictureFrameState *state = self->state;

    self->timer += deltaTime;
    switch (self->mode) {
    case 0: {
        VEC3 delta;

        Subtract(&delta, &self->pos, &g_pActivePlayer->pos);
        if (Length(&delta) < 1.0f) {
            unsigned int pressed = CONTROLLER_GetButtonsPressed__FUi(2);
            unsigned int wanted = D_L31_00286A88[state->step];

            if (pressed & wanted) {
                state->step++;
                state->color = 0xFF00FF00;
            } else if (pressed & ~wanted) {
                state->step = 0;
                state->color = 0xFF0000FF;
            }
            state->color = COLOR_Lerp__FUiUif(state->color, 0, 0.1f);
            DrawCard(&state->card, &self->pos,
                DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                    16, D_L31_002FDB20.id, 0, 1, 1, 1, 0, 3, 10, 0),
                state->color);
            UpdateCard(&state->card);
            if (state->step >= 5) {
                self->mode = 1;
                CONTROLLER_SetActiveContext__FUi(0x1000);
                state->step = 0;
                self->timer = 0.0f;
            }
        } else {
            state->step = 0;
        }
        break;
    }

    case 1:
        if (self->timer >= 1.5f) {
            self->timer = 0.0f;
            self->mode = 2;
            CutCamera_Activate__FP4Moby(params->camera);
        }
        break;

    case 2:
        if (self->timer >= 1.5f) {
            self->timer = 0.0f;
            self->mode = 3;
        }
        break;

    case 3:
        HUD_PromptShow__FiPcN21i(0, GetHelpStr__Fi(-0x156), 0, 0, 0);
        if (params->camera->mode == 0) {
            self->mode = 4;
        }
        break;

    case 4:
        self->timer = 0.0f;
        self->mode = 5;
        break;

    case 5:
        if (self->timer >= 1.5f) {
            self->timer = 0.0f;
            self->mode = 0;
            CONTROLLER_SetActiveContext__FUi(2);
        }
        break;
    }
}
