/* FIRECRACKER_GetBuiltinMaterial__FP20FIRECRACKER_Material27FIRECRACKER_SortedBuiltinID -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a material from the entry of the built-in sorted firecracker with the given number.
 */

typedef struct FIRECRACKER_Material FIRECRACKER_Material;

/* One built-in firecracker, 0x24 bytes. */
typedef struct BuiltinEntry {
    int unk_00;         /* 0x00 */
    char pad_04[0x20];
} BuiltinEntry;

extern BuiltinEntry D_L01_003B3BE8[];
extern void func_L01_16AFB8(FIRECRACKER_Material *material, const BuiltinEntry *entry);

void FIRECRACKER_GetBuiltinMaterial__FP20FIRECRACKER_Material27FIRECRACKER_SortedBuiltinID(FIRECRACKER_Material *material, int id)
{
    func_L01_16AFB8(material, &D_L01_003B3BE8[id]);
}
