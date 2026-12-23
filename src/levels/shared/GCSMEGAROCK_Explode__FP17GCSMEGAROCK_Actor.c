/* GCSMEGAROCK_Explode__FP17GCSMEGAROCK_Actor -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the actor up: emits the explosion, throws off the body pieces and those of
 * the turrets that are still alive, then plays the explosion sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Turret {
    char pad_00[0x2C];
    unsigned char alive;        /* 0x2C */
    char pad_2D[3];
} Turret;

typedef struct GCSMEGAROCK_Actor {
    char pad_000[0x22C];
    VEC3 pos;                   /* 0x22C */
    char pad_238[0x17C];
    Turret turret[4];           /* 0x3B4 */
} GCSMEGAROCK_Actor;

typedef struct GCSSOUND_EmitterConfig {
    float f00;
} GCSSOUND_EmitterConfig;

extern GCSSOUND_EmitterConfig D_L24_0025C010[];
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(GCSMEGAROCK_Actor *actor, unsigned int piece);
extern void GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3(const GCSSOUND_EmitterConfig *config, const VEC3 *pos);

void GCSMEGAROCK_Explode__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *actor)
{
    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(1, &actor->pos);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 0);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 4);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 5);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 6);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 7);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 8);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 9);
    GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 10);
    if (actor->turret[0].alive)
        GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 2);
    if (actor->turret[1].alive)
        GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 11);
    if (actor->turret[2].alive)
        GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 1);
    if (actor->turret[3].alive)
        GCSMEGAROCK_ExplodePiece__FP17GCSMEGAROCK_ActorUi(actor, 3);
    GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3(D_L24_0025C010, &actor->pos);
}
