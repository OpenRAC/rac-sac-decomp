/* ElectricFloorSwitch_Draw__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the sheet of lightning of an electric floor switch over its box, with
 * the texture scrolled to its current place.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* The box in which the switch shocks. */
typedef struct Trigger {
    int field_00;
    VEC3 side;                      /* 0x04 */
    char pad_10[0x14];
    VEC3 front;                     /* 0x24 */
    char pad_30[4];
    VEC3 pos;                       /* 0x34 */
} Trigger;

typedef struct SwitchParams {
    Trigger *trigger;               /* 0x00 */
} SwitchParams;

typedef struct SwitchState {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char large;            /* 0x03 */
    struct Moby *owner;             /* 0x04 */
    unsigned int sound;             /* 0x08 */
    VEC3 front;                     /* 0x0C */
    VEC3 side;                      /* 0x18 */
    float frontLength;              /* 0x24 */
    float sideLength;               /* 0x28 */
    float scrollU;                  /* 0x2C */
    float scrollV;                  /* 0x30 */
} SwitchState;

typedef struct Moby {
    char pad_00[0x54];
    SwitchParams *params;           /* 0x54 */
    SwitchState *state;             /* 0x58 */
} Moby;

extern unsigned int D_L29_003C6AE8;

struct DrawObj;

extern struct DrawObj *DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(const VEC3 *pos, const VEC3 *axisU, const VEC3 *axisV,
    float width, float height, float u0, float u1, float v0, float v1, unsigned int color0, unsigned int color1,
    unsigned int material, unsigned int flags);

void ElectricFloorSwitch_Draw__FP4Moby(Moby *self)
{
    SwitchState *state = self->state;
    SwitchParams *params = self->params;
    float height = 2.0f * state->sideLength;
    float width = 2.0f * state->frontLength;

    DRAW_DrawTessellated3dCard__FPC4VEC3N20ffffffUiUiUiUi(&params->trigger->pos, &state->side, &state->front,
        width, height, state->scrollU, state->scrollU + 3.0f,
        state->scrollV, state->scrollV + 10.0f, 0xEEDDCCCC, 0xEEDDCCCC, D_L29_003C6AE8, 0);
}
