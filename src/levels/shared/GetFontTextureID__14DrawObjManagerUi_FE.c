/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x2C388];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_FE_0F4F7C;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_FE_0F4F7C->fontTextureIds[index];
}
