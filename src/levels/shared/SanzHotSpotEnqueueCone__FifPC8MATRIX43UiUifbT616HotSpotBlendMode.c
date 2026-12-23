/* SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a cone to the list of hot spots to draw this frame, unless the list
 * already holds twelve.
 */

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct SanzHotSpot {
    int shape;                              /* 0x00: 0 cone, 1 cylinder */
    int segments;                           /* 0x04 */
    float radius;                           /* 0x08 */
    MATRIX43 matrix;                        /* 0x0C */
    unsigned int color;                     /* 0x3C */
    unsigned int unk_40;                    /* 0x40 */
    float unk_44;                           /* 0x44 */
    unsigned char unk_48;                   /* 0x48 */
    unsigned char cameraInside;             /* 0x49 */
    int blendMode;                          /* 0x4C */
} SanzHotSpot;

extern unsigned char s_sanzNumHotSpots;
extern SanzHotSpot s_sanzHotSpots[];
extern void SanzHotSpotInit__Fv(void);

void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int segments, float radius, const MATRIX43 *matrix,
    unsigned int color, unsigned int unk_40, float unk_44, int unk_48, int cameraInside, int blendMode)
{
    SanzHotSpotInit__Fv();
    if (s_sanzNumHotSpots < 12) {
        SanzHotSpot *spot = &s_sanzHotSpots[s_sanzNumHotSpots++];

        spot->shape = 0;
        spot->segments = segments;
        spot->radius = radius;
        spot->matrix = *matrix;
        spot->color = color;
        spot->unk_40 = unk_40;
        spot->unk_44 = unk_44;
        spot->unk_48 = unk_48;
        spot->blendMode = blendMode;
        spot->cameraInside = cameraInside;
    }
}
