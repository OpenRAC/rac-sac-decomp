/* DancePlantEvent_PlayerPostAnimOverride__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the watering animation has not passed frame time 6, drips water from
 * the player's hand bone; then advances the byte at 0x79 on every other frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DripVelocity {
    float unk_00;
    float unk_04;
} DripVelocity;

typedef struct DripEmitter {
    VEC3 pos;           /* 0x00 */
    DripVelocity vel;   /* 0x0C */
    float floorHeight;  /* 0x14 */
} DripEmitter;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;              /* 0x30 */
    char pad_3C[0x3D];
    unsigned char unk_79;  /* 0x79 */
} Moby;

extern unsigned int g_frameCount;
extern DripVelocity D_L07_00299000;
extern char D_L07_00299028[];
extern int D_L07_0025B13C;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void Drip_Emit__FP11DripEmitterPC10DripConfigUii(DripEmitter *emitter, const void *config, unsigned int count, int system);

void DancePlantEvent_PlayerPostAnimOverride__FP4Moby(Moby *self)
{
    if (MOBY_GetMobyAnimTime__FPC4Moby(self) <= 6.0f) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if ((g_frameCount & 7) == i) {
                DripEmitter emitter;

                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &emitter.pos, 9, 1, 0);
                emitter.vel = D_L07_00299000;
                emitter.floorHeight = self->pos.y;
                Drip_Emit__FP11DripEmitterPC10DripConfigUii(&emitter, D_L07_00299028, 1, D_L07_0025B13C);
            }
        }
    }
    if ((g_frameCount & 1) == 0) {
        self->unk_79++;
    }
}
