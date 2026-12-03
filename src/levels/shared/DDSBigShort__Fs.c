short DDSBigShort__Fs(short word)
{
    return (short)(((word & 0xFF00) >> 8) | ((word & 0xFF) << 8));
}
