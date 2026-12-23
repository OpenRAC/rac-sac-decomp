/* LoadANIMIFFCB__10ApeAnimDefRQ23IFF7CReaderPv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads an animation from a file and adds it to the current animation library, under the
 * given name hash or else under its own.
 */

typedef struct ApeAnimDef {
    unsigned int hash;              /* 0x00 */
} ApeAnimDef;

struct CReader;
struct AnimLibrary;

extern unsigned int _19ApeAnimationLibrary$m_animLibrary;
extern ApeAnimDef *StreamInAnimation__10ApeAnimDefRQ23IFF7CReader(struct CReader *reader);
extern struct AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern void AddMotion__19ApeAnimationLibraryUiP10ApeAnimDef(struct AnimLibrary *self,
                                                            unsigned int hash, ApeAnimDef *anim);

int LoadANIMIFFCB__10ApeAnimDefRQ23IFF7CReaderPv(struct CReader *reader, void *name)
{
    ApeAnimDef *anim = StreamInAnimation__10ApeAnimDefRQ23IFF7CReader(reader);
    struct AnimLibrary *library =
        GetAnimationLibrary__19ApeAnimationLibraryUi(_19ApeAnimationLibrary$m_animLibrary);

    if (name != 0) {
        AddMotion__19ApeAnimationLibraryUiP10ApeAnimDef(library, (unsigned int)name, anim);
    } else {
        AddMotion__19ApeAnimationLibraryUiP10ApeAnimDef(library, anim->hash, anim);
    }
    return 1;
}
