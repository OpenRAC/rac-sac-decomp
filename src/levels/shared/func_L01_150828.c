/* func_L01_150828 -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the four materials of an effect from its description: each one is the
 * base material with the wanted particle texture, or 0 when there is no base.
 */

typedef struct MaterialDesc {
    int texture;                        /* 0x00: index, -1 for none */
    unsigned int material;              /* 0x04 */
} MaterialDesc;

typedef struct EffectDesc {
    int field_00;                       /* 0x00 */
    MaterialDesc parts[4];              /* 0x04 */
} EffectDesc;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

static __inline__ int IsValid(int index)
{
    return index != -1;
}

static __inline__ int GetTexture(int index)
{
    return IsValid(index) ? g_ParticleTextureHandles[index] : 0;
}

static __inline__ unsigned int MakeMaterial(unsigned int material, int texture)
{
    return material != 0 ? DRAW_SetMaterialTexHandle__FUii(material, texture) : 0;
}

void func_L01_150828(unsigned int *materials, const EffectDesc *desc)
{
    int texture0 = GetTexture(desc->parts[0].texture);
    int texture1 = GetTexture(desc->parts[1].texture);
    int texture2 = GetTexture(desc->parts[2].texture);
    int texture3 = GetTexture(desc->parts[3].texture);

    materials[0] = MakeMaterial(desc->parts[0].material, texture0);
    materials[1] = MakeMaterial(desc->parts[1].material, texture1);
    materials[2] = MakeMaterial(desc->parts[2].material, texture2);
    materials[3] = MakeMaterial(desc->parts[3].material, texture3);
}
