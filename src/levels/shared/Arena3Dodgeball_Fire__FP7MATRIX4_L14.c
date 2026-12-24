/* Arena3Dodgeball_Fire__FP7MATRIX4 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a dodgeball at the given matrix and launches it along the forward row; returns the new object, or 0.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct DodgeballState {
    char pad_00[8];
    VEC3 direction;                         /* 0x08 */
} DodgeballState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    DodgeballState *state;                  /* 0x58 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

Moby *Arena3Dodgeball_Fire__FP7MATRIX4(MATRIX4 *matrix)
{
    Moby *ball = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xAD6E513E, 0xAD6E513E, matrix, 0);

    if (ball != 0) {
        CopyVec(&ball->state->direction, (const VEC3 *)&matrix->row[2]);
        ball->mode = 1;
    }
    return ball;
}
