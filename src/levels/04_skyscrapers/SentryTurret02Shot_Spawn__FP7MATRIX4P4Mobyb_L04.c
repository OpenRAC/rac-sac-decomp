/* SentryTurret02Shot_Spawn__FP7MATRIX4P4Mobyb -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a turret shot at a matrix and gives it its owner.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct ShotContent {
    Moby *owner;                    /* 0x00 */
    char pad_04[8];
    unsigned char hasSound;         /* 0x0C */
} ShotContent;

struct Moby {
    char pad_00[0x58];
    ShotContent *content;           /* 0x58 */
};

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);

Moby *SentryTurret02Shot_Spawn__FP7MATRIX4P4Mobyb(MATRIX4 *matrix, Moby *owner, int unused)
{
    Moby *shot;

    matrix->row[0].w = 0.0f;
    matrix->row[1].w = 0.0f;
    matrix->row[2].w = 0.0f;
    matrix->row[3].w = 1.0f;
    shot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xF0437C63, 0, matrix, 0);
    if (shot == 0) {
        return 0;
    } else {
        ShotContent *content = shot->content;

        content->owner = owner;
        content->hasSound = 1;
        return shot;
    }
}
