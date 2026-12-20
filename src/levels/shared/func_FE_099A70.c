/* func_FE_099A70 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When given the sentinel index and a valid owner, resets the animation
 * library's bin map header and registers it with the bin map manager.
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

extern ApeTBinMapBase _19ApeAnimationLibrary$m_library;
extern char D_FE_0012E660[];
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *base);

void func_FE_099A70(void *owner, int slot)
{
    if (slot != 0xFFFF)
        return;
    if (owner == 0)
        return;

    _19ApeAnimationLibrary$m_library.field_00 = 0;
    _19ApeAnimationLibrary$m_library.field_14 &= -2;
    _19ApeAnimationLibrary$m_library.field_04 = 8;
    _19ApeAnimationLibrary$m_library.vtable = D_FE_0012E660;
    _19ApeAnimationLibrary$m_library.field_02 = 0;
    _19ApeAnimationLibrary$m_library.field_08 = 0;
    _19ApeAnimationLibrary$m_library.field_10 = 0;
    _19ApeAnimationLibrary$m_library.field_18 = 0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&_19ApeAnimationLibrary$m_library);
    _19ApeAnimationLibrary$m_library.field_1C = 0;
}
