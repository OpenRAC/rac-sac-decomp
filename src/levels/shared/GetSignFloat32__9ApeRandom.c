struct ApeRandom {
    unsigned char reserved[4];
    int state;
};

extern unsigned int _GetNextInt__9ApeRandom(struct ApeRandom *random);

float GetSignFloat32__9ApeRandom(struct ApeRandom *random)
{
    float sign = (float)((random->state >> 31) | 1);

    _GetNextInt__9ApeRandom(random);
    return sign;
}
