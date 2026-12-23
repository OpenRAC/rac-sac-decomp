/* GCSTRAWLER_Explode__FP16GCSTRAWLER_Actor -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the trawler up: a firecracker, four flying pieces and a sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSTRAWLER_Actor {
    char pad_000[0x130];
    VEC3 pos;                               /* 0x130 */
} GCSTRAWLER_Actor;

typedef struct GCSSOUND_EmitterConfig GCSSOUND_EmitterConfig;

extern const GCSSOUND_EmitterConfig D_L24_0025C5D8;

extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id,
                                                                            const VEC3 *pos);
extern void GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(GCSTRAWLER_Actor *self,
                                                            unsigned int piece);
extern void GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3(const GCSSOUND_EmitterConfig *config,
                                                              const VEC3 *pos);

void GCSTRAWLER_Explode__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self)
{
    const VEC3 *pos = &self->pos;

    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, pos);
    GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 0);
    GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 1);
    GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 5);
    GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(self, 6);
    GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3(&D_L24_0025C5D8, pos);
}
