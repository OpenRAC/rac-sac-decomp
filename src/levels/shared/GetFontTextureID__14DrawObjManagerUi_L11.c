/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x223F8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L11_26DD04;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L11_26DD04->fontTextureIds[index];
}
