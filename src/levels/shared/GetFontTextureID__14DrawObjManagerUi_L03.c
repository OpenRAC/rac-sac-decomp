/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x3B55C];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L03_27E784;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L03_27E784->fontTextureIds[index];
}
