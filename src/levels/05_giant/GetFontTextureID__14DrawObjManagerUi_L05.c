/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x4EBF8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L05_1ECF84;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L05_1ECF84->fontTextureIds[index];
}
