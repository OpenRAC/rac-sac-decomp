/* VehicleObstacle_TranslateShrapnel__FPC4VEC3 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the shrapnel of every form of the obstacle type by the given offset.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x48];
    unsigned char formCount;        /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Troupe LWSHRAPNEL_Troupe;

extern LWSHRAPNEL_Troupe **D_L08_001F06E8;
extern MobyType *D_L08_001F06EC;
extern void LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(LWSHRAPNEL_Troupe *troupe,
                                                               const VEC3 *offset);

void VehicleObstacle_TranslateShrapnel__FPC4VEC3(const VEC3 *offset)
{
    int i;

    for (i = 0; i < D_L08_001F06EC->formCount; i++) {
        if (D_L08_001F06E8[i] != 0)
            LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(D_L08_001F06E8[i], offset);
    }
}
