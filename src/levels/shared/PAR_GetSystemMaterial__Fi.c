/* Read the material handle from the selected particle-system record. */

struct ParticleSystem {
    unsigned int material;
    unsigned char remainder[0x28];
};

extern struct ParticleSystem D_L01_32240C[];

unsigned int PAR_GetSystemMaterial__Fi(int index)
{
    return D_L01_32240C[index].material;
}
