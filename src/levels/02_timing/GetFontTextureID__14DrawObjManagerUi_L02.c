/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x374B8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L02_1FBA84;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L02_1FBA84->fontTextureIds[index];
}
