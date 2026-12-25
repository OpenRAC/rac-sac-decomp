/* CardGameBomb_Init__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall of the bomb from rest.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CardGameBomb {
    VEC3 velocity;             /* 0x00 */
    unsigned char falling;     /* 0x0C */
    int field_10;              /* 0x10 */
} CardGameBomb;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameBomb *state;     /* 0x58 */
} Moby;

int CardGameBomb_Init__FP4Moby(Moby *self)
{
    CardGameBomb *bomb = self->state;

    bomb->falling = 1;
    bomb->velocity.x = 0.0f;
    bomb->velocity.y = 0.0f;
    bomb->velocity.z = 0.0f;
    bomb->field_10 = 0;
    return 1;
}
