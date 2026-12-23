/* Lvl01StatueArm_TypeInit__FP8MobyType -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the rotation of each statue arm pose from its angle and axis, and
 * looks up the sound of the moving arm.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} QUAT;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct StatueArmPose {
    VEC3 axis;                  /* 0x00 */
    float angle;                /* 0x0C */
    float duration;             /* 0x10 */
} StatueArmPose;

typedef struct MobyType MobyType;

extern StatueArmPose D_L01_002AC868[2];
extern QUAT D_L01_003B0790[2];
extern SOUND_ASSET_HANDLE D_L01_003B07B0;

extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);
extern void Quat_Normalize__FP4QUAT(QUAT *q);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

void Lvl01StatueArm_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int i;
    SOUND_ASSET_HANDLE sound;

    for (i = 0; i < 2; i++) {
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&D_L01_003B0790[i], D_L01_002AC868[i].angle, &D_L01_002AC868[i].axis);
        Quat_Normalize__FP4QUAT(&D_L01_003B0790[i]);
    }
    LOADER_FindSound__FUiUi(&sound, 0x6DBE0EA3, 0xF970CAFF);
    D_L01_003B07B0 = sound;
}
