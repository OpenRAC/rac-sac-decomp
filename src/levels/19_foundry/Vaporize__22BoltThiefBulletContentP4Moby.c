/* Vaporize__22BoltThiefBulletContentP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the vaporize effect at the bullet's position and plays its sound.
 * The result of the sound call is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct SoundParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int sound;         /* 0x10 */
    unsigned char unk_14;
} SoundParams;

extern SoundParams D_L19_002B94C0;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos,
                                              unsigned int sound, unsigned char flag);

void Vaporize__22BoltThiefBulletContentP4Moby(void *self, Moby *moby)
{
    const VEC3 *pos = &moby->pos;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(15, pos);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L19_002B94C0.unk_00, D_L19_002B94C0.unk_04, D_L19_002B94C0.unk_08,
                                       D_L19_002B94C0.unk_0C, pos, D_L19_002B94C0.sound, D_L19_002B94C0.unk_14);
}
