/* GooShrapnel_Translate__FPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the shrapnel of every form by the given offset.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x48];
    unsigned char numForms;             /* 0x48 */
} MobyType;

typedef struct ShrapnelGroup {
    char pad_00[0x34];
} ShrapnelGroup;

extern MobyType *D_L27_0020BDFC;
extern ShrapnelGroup D_L27_00342598[];

extern void LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(void *troupe, const VEC3 *offset);

void GooShrapnel_Translate__FPC4VEC3(const VEC3 *offset)
{
    unsigned int i;

    for (i = 0; i < D_L27_0020BDFC->numForms; i++) {
        LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(&D_L27_00342598[i], offset);
    }
}
