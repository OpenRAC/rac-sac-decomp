/* CAMDRIVER_Teleport__FPC4VEC3 -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves everything the camera driver remembers along with the player, when the player is
 * teleported: the camera, its targets, and the last places it went through.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CameraTrailPoint {
    VEC3 position;                  /* 0x00 */
    char pad_0C[0x24];
} CameraTrailPoint;

typedef struct CameraDriver {
    VEC3 position;                  /* 0x000 */
    char pad_00C[0x130];
    VEC3 focus;                     /* 0x13C */
    VEC3 eye;                       /* 0x148 */
    VEC3 anchor;                    /* 0x154 */
    char pad_160[8];
    VEC3 lastEye;                   /* 0x168 */
    char pad_174[0x90];
    VEC3 followTarget;              /* 0x204 */
    char pad_210[0x14];
    VEC3 followEye;                 /* 0x224 */
    char pad_230[0x90];
    VEC3 orbitCenter;               /* 0x2C0 */
    char pad_2CC[0x94];
    VEC3 lockTarget;                /* 0x360 */
    char pad_36C[0x24];
    VEC3 lockEye;                   /* 0x390 */
    char pad_39C[0x14];
    VEC3 blendStartEye;             /* 0x3B0 */
    VEC3 blendStartFocus;           /* 0x3BC */
    char pad_3C8[0x18];
    VEC3 blendEndEye;               /* 0x3E0 */
    char pad_3EC[0x24];
    VEC3 shakeCenter;               /* 0x410 */
    char pad_41C[0x14];
    VEC3 finalEye;                  /* 0x430 */
    VEC3 finalFocus;                /* 0x43C */
    char pad_448[0x48];
    CameraTrailPoint trail[128];    /* 0x490 */
} CameraDriver;

extern CameraDriver D_L01_002D5BD0;

static __inline__ void Move(VEC3 *position, const VEC3 *offset)
{
    position->x += offset->x;
    position->y += offset->y;
    position->z += offset->z;
}

void CAMDRIVER_Teleport__FPC4VEC3(const VEC3 *offset)
{
    CameraDriver *driver = &D_L01_002D5BD0;
    int i;

    Move(&driver->position, offset);
    Move(&driver->eye, offset);
    Move(&driver->focus, offset);
    Move(&driver->anchor, offset);
    Move(&driver->lastEye, offset);
    Move(&driver->followTarget, offset);
    Move(&driver->followEye, offset);
    Move(&driver->orbitCenter, offset);
    Move(&driver->lockTarget, offset);
    Move(&driver->lockEye, offset);
    Move(&driver->blendStartEye, offset);
    Move(&driver->blendStartFocus, offset);
    Move(&driver->blendEndEye, offset);
    Move(&driver->shakeCenter, offset);
    Move(&driver->finalEye, offset);
    Move(&driver->finalFocus, offset);
    for (i = 0; i < 128; i++)
        Move(&D_L01_002D5BD0.trail[i].position, offset);
}
