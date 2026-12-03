/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x4355C];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L09_27CA84;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L09_27CA84->fontTextureIds[index];
}
