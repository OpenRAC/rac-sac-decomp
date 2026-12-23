/* func_FE_064FA8 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static construction of the texture set module: sets the default vector to
 * (0, 0, 0, 1), builds the texture set map and registers it.
 * Adapted from rac-sac-decomp src/levels/shared/func_FE_099A70.c.
 */

typedef struct ApeTBinMapBase ApeTBinMapBase;

struct ApeTBinMapBase
{
    short field_00;                 /* 0x00 */
    short field_02;                 /* 0x02 */
    short field_04;                 /* 0x04 */
    char pad_06[2];                 /* 0x06 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
    int field_1C;                   /* 0x1C */
};

typedef struct Vector4
{
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} Vector4;

extern ApeTBinMapBase s_pTextureSetMap;
extern Vector4 D_FE_001BF3C8;
extern char D_FE_00125080[];
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *base);

static __inline__ void Vector4_Set(Vector4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

void func_FE_064FA8(int initialize, int priority)
{
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;

    Vector4_Set(&D_FE_001BF3C8, 0.0f, 0.0f, 0.0f, 1.0f);

    s_pTextureSetMap.field_00 = 0;
    s_pTextureSetMap.field_04 = 8;
    s_pTextureSetMap.field_14 &= -2;
    s_pTextureSetMap.vtable = D_FE_00125080;
    s_pTextureSetMap.field_02 = 0;
    s_pTextureSetMap.field_08 = 0;
    s_pTextureSetMap.field_10 = 0;
    s_pTextureSetMap.field_18 = 0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&s_pTextureSetMap);
    s_pTextureSetMap.field_1C = 0;
}
