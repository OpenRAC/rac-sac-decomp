/* CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance -- 416 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the camera the point to look at: at once, blended over the given time, or by
 * following it, and remembers the object that belongs to it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ApeGeomInstance ApeGeomInstance;

typedef struct CamTarget {
    VEC3 pos;                               /* 0x00 */
    VEC3 blendStart;                        /* 0x0C */
    VEC3 goal;                              /* 0x18 */
    float blend;                            /* 0x24 */
    float blendTime;                        /* 0x28 */
    VEC3 unk_2C;                            /* 0x2C */
} CamTarget;

typedef struct CamDriver {
    char pad_00[0x40] __attribute__((aligned(8)));
    unsigned char unk_40_0 : 8;
    unsigned char unk_8 : 1;                /* bit 8 */
    unsigned char unk_40_9 : 4;
    unsigned char unk_13 : 1;               /* bit 13 */
    unsigned char unk_40_14 : 2;
    unsigned char blending : 1;             /* bit 16 */
    unsigned char unk_40_17 : 7;
    unsigned char unk_40_24 : 8;
    VEC3 goalUp;                            /* 0x44 */
    char pad_50[0x11C];
    CamTarget target;                       /* 0x16C */
    char pad_1A4[0xAC];
    ApeGeomInstance *instance;              /* 0x250 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;

static __inline__ unsigned char IsUnk13Set(const CamDriver *driver)
{
    return driver->unk_13;
}

static __inline__ unsigned char IsBlending(const CamDriver *driver)
{
    return driver->blending;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SnapTo(CamTarget *target, const VEC3 *pos)
{
    target->pos = target->goal = target->unk_2C = *pos;
}

void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap,
    float time, ApeGeomInstance *instance)
{
    if (snap || IsUnk13Set(&D_L01_002D5BA0)) {
        SnapTo(&D_L01_002D5BA0.target, pos);
        D_L01_002D5BA0.target.blend = 1.0f;
        if (IsUnk13Set(&D_L01_002D5BA0)) {
            D_L01_002D5BA0.unk_8 = 1;
        }
        D_L01_002D5BA0.blending = 0;
    } else if (time > 0.0f) {
        D_L01_002D5BA0.target.blendStart = D_L01_002D5BA0.target.pos;
        D_L01_002D5BA0.target.goal = *pos;
        D_L01_002D5BA0.target.blend = 0.0f;
        D_L01_002D5BA0.target.blendTime = time;
        D_L01_002D5BA0.blending = 1;
    } else {
        D_L01_002D5BA0.target.goal = *pos;
        if (IsBlending(&D_L01_002D5BA0)) {
            Copy(&D_L01_002D5BA0.target.blendStart, &D_L01_002D5BA0.target.pos);
            D_L01_002D5BA0.target.blend = 0.0f;
            D_L01_002D5BA0.target.blendTime = 1.0f / 25.0f;
            D_L01_002D5BA0.blending = 0;
        }
    }
    D_L01_002D5BA0.instance = instance;
}
