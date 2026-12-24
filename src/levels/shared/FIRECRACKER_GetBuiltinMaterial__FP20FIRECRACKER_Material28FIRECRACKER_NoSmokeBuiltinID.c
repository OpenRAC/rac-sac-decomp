/* FIRECRACKER_GetBuiltinMaterial__FP20FIRECRACKER_Material28FIRECRACKER_NoSmokeBuiltinID -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a material from the entry of the built-in smokeless firecracker with the given number.
 */

typedef struct FIRECRACKER_Material FIRECRACKER_Material;
struct FIRECRACKER_NoSmokeConfig;

/* One built-in firecracker, 0x24 bytes. */
typedef struct BuiltinEntry {
    struct FIRECRACKER_NoSmokeConfig *config; /* 0x00 */
    char pad_04[0x20];
} BuiltinEntry;

extern BuiltinEntry D_L01_003B43A8[];
extern void func_L01_16AFB8(FIRECRACKER_Material *material, const BuiltinEntry *entry);

void FIRECRACKER_GetBuiltinMaterial__FP20FIRECRACKER_Material28FIRECRACKER_NoSmokeBuiltinID(FIRECRACKER_Material *material, int id)
{
    func_L01_16AFB8(material, &D_L01_003B43A8[id]);
}
