struct AglTexture {
    unsigned short references;
};

struct AglLoadScreen {
    struct AglTexture *background;
};

void SetBgd__13AglLoadScreenP10AglTexture(
    struct AglLoadScreen *screen, struct AglTexture *texture)
{
    screen->background = texture;
    if (texture != 0)
        ++texture->references;
}
