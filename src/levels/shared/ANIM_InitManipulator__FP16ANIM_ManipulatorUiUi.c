/* ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes an enabled manipulator of a bone: no rotation and unit scale.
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

typedef struct ANIM_Manipulator {
    unsigned char enabled;      /* 0x00 */
    unsigned int bone;          /* 0x04 */
    char pad_08[0xC];
    QUAT rotation;              /* 0x14 */
    VEC3 scale;                 /* 0x24 */
    unsigned int unk_30;        /* 0x30 */
} ANIM_Manipulator;

static __inline__ void Set(VEC3 *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
    unsigned int bone, unsigned int type)
{
    manipulator->bone = bone;
    manipulator->enabled = 1;
    manipulator->unk_30 = type;
    Set(&manipulator->scale, 1.0f, 1.0f, 1.0f);
    manipulator->rotation.w = 1.0f;
    manipulator->rotation.y = 0.0f;
    manipulator->rotation.z = 0.0f;
    manipulator->rotation.x = 0.0f;
}
