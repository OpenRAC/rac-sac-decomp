extern unsigned int fptoui(float value);

unsigned int Color4FtoU32_ABGR__FPf(float *components)
{
    unsigned int color = fptoui(components[0] * 255.0f) << 24;

    color |= fptoui(components[1] * 255.0f) << 16;
    color |= fptoui(components[2] * 255.0f) << 8;
    return color | fptoui(components[3] * 255.0f);
}
