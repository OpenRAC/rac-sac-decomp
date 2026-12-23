/* ShrapnelMoby_Translate__FPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the flying pieces of every kind of shrapnel object by an offset.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[0x34];
} LWSHRAPNEL_Troupe;

typedef struct MobyType {
    char pad_00[0x48];
    unsigned char numForms;         /* 0x48 */
} MobyType;

extern MobyType *D_L01_0026C7D0;
extern LWSHRAPNEL_Troupe D_L01_003B26D8[];

extern void LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(LWSHRAPNEL_Troupe *troupe,
                                                             const VEC3 *offset);

void ShrapnelMoby_Translate__FPC4VEC3(const VEC3 *offset)
{
    unsigned int i;

    for (i = 0; i < D_L01_0026C7D0->numForms; i++)
        LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(&D_L01_003B26D8[i], offset);
}
