/* SetDef__17ApeCameraInstanceP11ApeIDefBase -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera a new definition and takes over its transform, field of view
 * and physics.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeCameraDef {
    char pad_00[0x6C];
    void *physics;                  /* 0x6C */
    AVec3 transform[4];             /* 0x70 */
    float fov;                      /* 0xB0 */
} ApeCameraDef;

typedef struct ApeCameraInstance {
    char pad_000[0x10];
    AVec3 transform[4];             /* 0x010 */
    char pad_050[0x7C];
    ApeCameraDef *def;              /* 0x0CC */
    char pad_0D0[0x80];
    float fov;                      /* 0x150 */
} ApeCameraInstance;

extern void SetDef__6ApeObjP11ApeIDefBase(ApeCameraInstance *self, ApeCameraDef *def);
extern void Dirty__6ApeObj(ApeCameraInstance *self);
extern void SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase(ApeCameraInstance *instance, ApeCameraDef *def);

static __inline__ void CopyMtx(AVec3 *dst, const AVec3 *src)
{
    AVec3 x = src[0];
    AVec3 y = src[1];
    AVec3 z = src[2];
    AVec3 w = src[3];

    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
}

void SetDef__17ApeCameraInstanceP11ApeIDefBase(ApeCameraInstance *self, ApeCameraDef *def)
{
    if (def != self->def) {
        ApeCameraDef *current;

        SetDef__6ApeObjP11ApeIDefBase(self, def);
        current = self->def;
        if (current != 0) {
            self->fov = current->fov;
            CopyMtx(self->transform, current->transform);
            Dirty__6ApeObj(self);
            if (current->physics != 0)
                SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase(self, def);
        }
    }
}
