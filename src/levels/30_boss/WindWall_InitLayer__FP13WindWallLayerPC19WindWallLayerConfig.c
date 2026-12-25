/* WindWall_InitLayer__FP13WindWallLayerPC19WindWallLayerConfig -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the layer a random starting angle and its rotation per frame, both kept
 * as a sine and cosine pair.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct WindWallLayer {
    VEC2 angle;                     /* 0x00 */
    VEC2 spin;                      /* 0x08 */
} WindWallLayer;

typedef struct WindWallLayerConfig {
    char pad_00[0x30];
    float spinSpeed;                /* 0x30 */
} WindWallLayerConfig;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandRange(float min, float range)
{
    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ void SinCos(float angle, float *sinOut, float *cosOut)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    *cosOut = cosine;
    *sinOut = sine;
}

void WindWall_InitLayer__FP13WindWallLayerPC19WindWallLayerConfig(WindWallLayer *layer, const WindWallLayerConfig *config)
{
    SinCos(RandRange(-3.14159274f, 6.28318548f), &layer->angle.x, &layer->angle.y);
    SinCos(config->spinSpeed, &layer->spin.x, &layer->spin.y);
}
