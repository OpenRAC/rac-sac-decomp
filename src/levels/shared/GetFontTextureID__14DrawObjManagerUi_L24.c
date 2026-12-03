/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x487F8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L24_20B304;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L24_20B304->fontTextureIds[index];
}
