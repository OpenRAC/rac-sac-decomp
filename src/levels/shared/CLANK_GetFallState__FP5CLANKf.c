/* CLANK_GetFallState__FP5CLANKf -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells what a falling Clank has reached: nothing, the ground, water, or one of
 * the special surfaces, and sets his height to match.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ClankDrown {
    char pad_00[0x34];
} ClankDrown;

typedef struct CLANK {
    char pad_000[0x34];
    float height;                           /* 0x034 */
    char pad_038[0x78];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0xC4C];
    ClankDrown drown;                       /* 0xD00 */
    VEC3 groundNormal;                      /* 0xD34 */
} CLANK;

extern int CanActivate__10ClankDrown(ClankDrown *self);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(CLANK *player, float *ground, float up, float down, float *water, int *status, VEC3 *normal);
extern void CLANK_Wade__FP5CLANKf(CLANK *self, float water);

static __inline__ int IsStatus(int status, int value)
{
    return status == value;
}

int CLANK_GetFallState__FP5CLANKf(CLANK *self, float up)
{
    float ground;
    float water;
    int status;
    int result;
    int state;
    float height;

    if (CanActivate__10ClankDrown(&self->drown)) {
        return 3;
    }
    if (self->fallSpeed > 0.0f) {
        return 0;
    }
    ground = 0.0f;
    water = 0.0f;
    result = PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(self, &ground, up, 0.7f, &water, &status, &self->groundNormal);
    if (status == 2 && self->height < water && water - ground >= 1.0f) {
        self->height = water;
        return 3;
    }
    if (result == 5) {
        height = ground;
        state = 2;
    } else if (result == 7) {
        height = ground;
        state = 4;
    } else if (result != 0) {
        return 0;
    } else {
        if (IsStatus(status, 2)) {
            if (!(self->height <= ground)) {
                return 0;
            }
            CLANK_Wade__FP5CLANKf(self, water);
        }
        height = ground;
        state = 1;
    }
    self->height = height;
    return state;
}
