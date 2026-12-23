/* Spotlight_Create__FPC8MATRIX43PC15SpotlightParams -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a spotlight from the pool and sets it up; returns 0 when none is free.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct Spotlight {
    MATRIX43 matrix;                /* 0x00 */
    const struct SpotlightParams *params;   /* 0x30 */
} Spotlight;

extern void func_L01_116B18(Spotlight *spotlight);

typedef struct ACTOR_Troupe ACTOR_Troupe;

extern ACTOR_Troupe D_L01_003B2B10;
extern Spotlight *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, ACTOR_Troupe *troupe, int count);

Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *matrix,
                                                             const struct SpotlightParams *params)
{
    int emitted;
    Spotlight *spotlight = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, &D_L01_003B2B10, 1);

    if (emitted == 0)
        return 0;
    spotlight->matrix = *matrix;
    spotlight->params = params;
    func_L01_116B18(spotlight);
    return spotlight;
}
