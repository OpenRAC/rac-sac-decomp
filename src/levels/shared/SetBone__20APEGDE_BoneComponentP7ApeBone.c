/* SetBone__20APEGDE_BoneComponentP7ApeBone -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the component to a bone and takes over its current position, rotation
 * and scale.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} QUAT;

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimCompositor ApeAnimCompositor;

typedef struct APEGDE_BoneComponent {
    ApeAnimChannel *rotChannel;             /* 0x00 */
    ApeAnimChannel *posChannel;             /* 0x04 */
    ApeAnimChannel *scaleChannel;           /* 0x08 */
    ApeAnimCompositor *compositor;          /* 0x0C */
    struct ApeBone *bone;                   /* 0x10 */
    VEC3 pos;                               /* 0x14 */
    QUAT rot;                               /* 0x20 */
    VEC3 scale;                             /* 0x30 */
} APEGDE_BoneComponent;

extern VEC3 GetPos__20APEGDE_BoneComponent(APEGDE_BoneComponent *self);
extern QUAT GetRot__20APEGDE_BoneComponent(APEGDE_BoneComponent *self);
extern VEC3 GetScale__20APEGDE_BoneComponent(APEGDE_BoneComponent *self);

void SetBone__20APEGDE_BoneComponentP7ApeBone(APEGDE_BoneComponent *self, struct ApeBone *bone)
{
    VEC3 vector;
    QUAT rot;

    self->bone = bone;
    vector = GetPos__20APEGDE_BoneComponent(self);
    self->pos = vector;
    rot = GetRot__20APEGDE_BoneComponent(self);
    self->rot = rot;
    vector = GetScale__20APEGDE_BoneComponent(self);
    self->scale = vector;
}
