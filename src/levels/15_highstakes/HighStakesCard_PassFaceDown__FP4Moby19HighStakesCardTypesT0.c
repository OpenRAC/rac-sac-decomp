/* HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes a card to another holder: stops the line of a card that is already
 * travelling, turns the given card face down and starts a new line and the passing sound
 * from the card's place to the target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct SOUND_ASSET_HANDLE { int data[2]; } SOUND_ASSET_HANDLE;
typedef struct Line_Group { char data[0x60]; } Line_Group;

typedef struct HighStakesCardState {
    char pad_00[5];
    unsigned char lineActive;               /* 0x05 */
    char pad_06[0x12];
    struct Moby *target;                    /* 0x18 */
    char pad_1C[8];
    Line_Group line;                        /* 0x24 */
    MATRIX3 basis;                          /* 0x84 */
    float angle;                            /* 0xA8 */
    int sound;                              /* 0xAC */
} HighStakesCardState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char card;                     /* 0x46 */
    char pad_47[0x11];
    HighStakesCardState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct LineType { int id; } LineType;
extern LineType D_L15_0025980C;
extern const char D_L15_00298498[];
extern const SOUND_ASSET_HANDLE D_L15_003977A0;
extern void Line_Stop__FP10Line_Group(Line_Group *line);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *line, int type, const VEC3 *from, const VEC3 *to, const void *params);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *dst, const MATRIX4 *src);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(Moby *self, int card, Moby *target)
{
    HighStakesCardState *state = self->state;

    if (self->mode >= 7 && self->mode <= 9)
        Line_Stop__FP10Line_Group(&state->line);
    self->mode = 7;
    self->card = card | 0x80;
    self->timer = 0.0f;
    state->lineActive = 1;
    state->target = target;
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->line, D_L15_0025980C.id, &self->pos, &target->pos, D_L15_00298498);
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&state->basis, (const MATRIX4 *)self);
    state->angle = 0.0f;
    state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_003977A0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
