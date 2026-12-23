/* MusicNote_CreateGroup__FP14MusicNoteGroupPC15MusicNoteConfigiUiP4VEC3 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle group of the music notes, keeps the owner's color, position and
 * configuration, and stores the sine and cosine of the two configured angles.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MusicNoteConfig {
    char pad_00[8];
    float field_08;                         /* 0x08 */
    char pad_0C[4];
    float field_10;                         /* 0x10 */
} MusicNoteConfig;

typedef struct MusicNoteGroup {
    char pad_00[0x14];
    VEC3 *position;                         /* 0x14 */
    unsigned int color;                     /* 0x18 */
    float sin1C;                            /* 0x1C */
    float cos20;                            /* 0x20 */
    float sin24;                            /* 0x24 */
    float cos28;                            /* 0x28 */
    const MusicNoteConfig *config;          /* 0x2C */
} MusicNoteGroup;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *cosine = c;
    *sine = s;
}

void MusicNote_CreateGroup__FP14MusicNoteGroupPC15MusicNoteConfigiUiP4VEC3(MusicNoteGroup *group,
    const MusicNoteConfig *config, int count, unsigned int color, VEC3 *position)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(group, count, 0);
    group->color = color;
    group->position = position;
    group->config = config;
    SinCos(config->field_08, &group->sin1C, &group->cos20);
    SinCos(config->field_10, &group->sin24, &group->cos28);
}
