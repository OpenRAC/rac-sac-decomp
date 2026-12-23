/* ScrewChunk_Spawn__FUiP4MobyP7MATRIX4 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one of the screw's chunks at the given matrix and stores its index and
 * the screw it belongs to; returns the new object, or 0 when there is none.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct ScrewChunkState {
    char pad_00[0x18];
    unsigned int index;                     /* 0x18 */
    Moby *screw;                            /* 0x1C */
} ScrewChunkState;

struct Moby {
    char pad_00[0x58];
    ScrewChunkState *state;                 /* 0x58 */
};

extern unsigned int D_L03_002D8128[];
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char n);

Moby *ScrewChunk_Spawn__FUiP4MobyP7MATRIX4(unsigned int index, Moby *screw, MATRIX4 *matrix)
{
    Moby *chunk = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xE27DB856, D_L03_002D8128[index], matrix, 0);
    ScrewChunkState *state;

    if (chunk == 0)
        return 0;
    state = chunk->state;
    state->screw = screw;
    state->index = index;
    return chunk;
}
