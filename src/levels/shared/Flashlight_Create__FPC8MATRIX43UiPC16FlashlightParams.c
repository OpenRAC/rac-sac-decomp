/* Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a flashlight from the troupe and sets it up with its parameters,
 * color and matrix. Returns null when none is free.
 */

typedef struct MATRIX43 MATRIX43;
typedef struct FlashlightParams FlashlightParams;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct Flashlight {
    char pad_00[0x70];
    const FlashlightParams *params;     /* 0x70 */
    unsigned int color;                 /* 0x74 */
} Flashlight;

extern ACTOR_Troupe D_L01_003B2AD0;

extern Flashlight *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(Flashlight *self, const MATRIX43 *matrix);

Flashlight *Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(const MATRIX43 *matrix, unsigned int color, const FlashlightParams *params)
{
    int ok;
    Flashlight *light = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L01_003B2AD0, 1);

    if (!ok)
        return 0;
    light->params = params;
    light->color = color;
    Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(light, matrix);
    return light;
}
