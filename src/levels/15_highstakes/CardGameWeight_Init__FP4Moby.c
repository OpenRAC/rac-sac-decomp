/* CardGameWeight_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall of the weight from rest.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CardGameWeight {
    VEC3 velocity;             /* 0x00 */
    unsigned char falling;     /* 0x0C */
} CardGameWeight;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameWeight *state;   /* 0x58 */
} Moby;

int CardGameWeight_Init__FP4Moby(Moby *self)
{
    CardGameWeight *weight = self->state;

    weight->velocity.x = 0.0f;
    weight->velocity.y = 0.0f;
    weight->velocity.z = 0.0f;
    weight->falling = 1;
    return 1;
}
