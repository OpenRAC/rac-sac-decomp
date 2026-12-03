void ByteReverse__FRUc(unsigned char *byte)
{
    unsigned char original = *byte;
    unsigned int pairs = ((original >> 1) & 0x55U) | ((original * 2) & 0x1AAU);
    unsigned int groups = ((pairs >> 2) & 0x33U) | ((pairs * 4) & 0x7CCU);

    *byte = ((groups & 0xFFU) >> 4) | (groups << 4);
}
