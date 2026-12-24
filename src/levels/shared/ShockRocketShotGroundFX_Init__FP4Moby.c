/* ShockRocketShotGroundFX_Init__FP4Moby -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the four ground effect configurations from the default one, clears
 * the effect's state and snaps it to the floor.
 *
 * As in the original code, the first field of the state is cleared twice, the first
 * time behind a null test.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GroundFXConfig {
    float values[30];
} GroundFXConfig;

typedef struct GroundFXState {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
} GroundFXState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    GroundFXState *state;           /* 0x58 */
    char pad_5C[0x14];
    float field_70;                 /* 0x70 */
} Moby;

extern GroundFXConfig D_L03_003DABE8;
extern GroundFXConfig D_L03_003DDA08;
extern GroundFXConfig D_L03_003DDA80;
extern GroundFXConfig D_L03_003DDAF8;
extern GroundFXConfig D_L03_003DDB70;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

static __inline__ GroundFXState *ConstructState(GroundFXState *state)
{
    if (state != 0)
        state->field_00 = 0;
    return state;
}

unsigned char ShockRocketShotGroundFX_Init__FP4Moby(Moby *self)
{
    GroundFXState *state = ConstructState(self->state);

    D_L03_003DDA08 = D_L03_003DABE8;
    D_L03_003DDA80 = D_L03_003DABE8;
    D_L03_003DDAF8 = D_L03_003DABE8;
    D_L03_003DDB70 = D_L03_003DABE8;
    self->field_70 = 2.0f;
    state->field_04 = 0;
    state->field_00 = 0;
    return (unsigned char)GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 10.0f, 0, 1) != 0;
}
