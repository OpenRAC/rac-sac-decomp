/* GCSHIP_SoundUpdate__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the engine sound of the ship to the ship's position.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 right, up, forward, pos; } MATRIX43;
typedef struct GCSSOUND_Handle { int id[4]; } GCSSOUND_Handle;

typedef struct GCSHIP {
    char pad_000[0x34];
    GCSSOUND_Handle engineSound;            /* 0x034 */
    char pad_044[0x58];
    MATRIX43 matrix;                        /* 0x09C */
} GCSHIP;

extern GCSHIP g_gcship;
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);

void GCSHIP_SoundUpdate__Fv(void)
{
    GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&g_gcship.engineSound, &g_gcship.matrix.pos);
}
