/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x323F8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L17_1E3F04;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L17_1E3F04->fontTextureIds[index];
}
