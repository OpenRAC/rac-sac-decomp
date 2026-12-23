/* CLANK_UpdateOnGround__FP5CLANK -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps Clank on the ground: eases his height towards the ground below, wades
 * or floats in water, and starts the fall when there is no ground.
 */

typedef struct State {
    int unk_00;                             /* 0x00 */
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct CLANK {
    char pad_000[0x34];
    float height;                           /* 0x034 */
    char pad_038[0x78];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0x120];
    EasedValue easedHeight;                 /* 0x1D4 */
    char pad_1EC[0x8C8];
    StateMachine states;                    /* 0xAB4 */
    char pad_ABC[0x44];
    float unk_B00;                          /* 0xB00 */
    char pad_B04[0x94];
    State stateFall;                        /* 0xB98 */
    char pad_B9C[0x170];
    unsigned char inDeepWater;              /* 0xD0C */
} CLANK;

extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(CLANK *player, float *ground, float up, float down, float *water, int *status, void *normal);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern void CLANK_Wade__FP5CLANKf(CLANK *self, float water);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void CLANK_UpdateOnGround__FP5CLANK(CLANK *self)
{
    float ground;
    float water;
    int status;

    if (!PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(self, &ground, 0.5f, 0.7f, &water, &status, 0)) {
        self->easedHeight.target = ground;
        GU_AccelDescelFrameCorrect__FPffT0fff(&self->easedHeight.value, self->easedHeight.target, &self->easedHeight.speed,
            self->easedHeight.acceleration, self->easedHeight.deceleration, self->easedHeight.maxSpeed);
        self->height = self->easedHeight.value;
        if (status == 2) {
            if (water - ground <= 1.0f) {
                CLANK_Wade__FP5CLANKf(self, water);
            } else {
                self->height = water;
                self->inDeepWater = 1;
            }
        }
    } else {
        self->fallSpeed = 0.0f;
        self->unk_B00 = 2.0f;
        SetActiveState__12StateMachineP5State(&self->states, &self->stateFall);
    }
}
