/* func_FE_0C1398 -- 2380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the shader profiles: constructs the profile object of
 * every shader of the game. A profile keeps its name, the hash of the name and
 * an array with room for two shaders.
 *
 * The file holds only the classes and the definitions of the static objects, in
 * their order. The compiler makes the function from them.
 *
 * The virtual functions stand in the order of the virtual tables. The classes of
 * the game also have a virtual destructor. It is left out here, because its
 * declaration would add code that destroys the static objects, and the game has
 * no such code.
 */

struct AglMaterial;
struct AglShader;
struct AglSubMeshRenderParams;
struct ApeAllocator;

namespace IFF {
namespace Material {
struct Header;
}
}

struct ApeHash {
    static unsigned int GenerateHash32(const char *text);
};

struct ApeHashStr {
    unsigned int hash;

    ApeHashStr(const char *text) { hash = ApeHash::GenerateHash32(text); }
};

struct ApeArrayBase {
    void *items;
    unsigned short count;
    unsigned short capacity;
    unsigned int size : 30;
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short itemSize;
    ApeAllocator *allocator;

    ApeArrayBase(unsigned int elementSize)
        : items(0), count(0), capacity(0), size(0), clear(0), unk_08_31(0), allocator(0)
    {
        itemSize = elementSize;
    }
    void Create(unsigned int capacity, ApeAllocator *allocator, bool clear);
};

template <class T> struct ApeTArray : ApeArrayBase {
    ApeTArray(unsigned int capacity) : ApeArrayBase(sizeof(T)) { Create(capacity, 0, false); }
};

class AglShaderProfile {
public:
    AglShaderProfile(const char *name) : name(name), hash(name), shaders(2) {}
    virtual void Load() = 0;
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);

private:
    const char *name;
    ApeHashStr hash;
    ApeTArray<AglShader *> shaders;
};

extern "C" const char D_FE_00136810[];
extern "C" const char D_FE_00136828[];
extern "C" const char D_FE_00136830[];
extern "C" const char D_FE_00136840[];
extern "C" const char D_FE_00136848[];
extern "C" const char D_FE_00136A28[];
extern "C" const char D_FE_00136B70[];
extern "C" const char D_FE_00136CC0[];
extern "C" const char D_FE_00136E70[];
extern "C" const char D_FE_00136F28[];
extern "C" const char D_FE_00137050[];
extern "C" const char D_FE_00137258[];
extern "C" const char D_FE_00137440[];
extern "C" const char D_FE_00137458[];
extern "C" const char D_FE_00137500[];
extern "C" const char D_FE_00137528[];
extern "C" const char D_FE_00137530[];
extern "C" const char D_FE_00137558[];
extern "C" const char D_FE_001377A8[];
extern "C" const char D_FE_001377B8[];
extern "C" const char D_FE_001377C8[];
extern "C" const char D_FE_001377D8[];
extern "C" const char D_FE_00137A18[];
extern "C" const char D_FE_00137A28[];

namespace Shader_Debug {
class AglShaderProfile_Debug : public AglShaderProfile {
public:
    AglShaderProfile_Debug() : AglShaderProfile(D_FE_00136810) {}
    virtual void Load();
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Primitive {
class AglShaderProfile_PrimTxr : public AglShaderProfile {
public:
    AglShaderProfile_PrimTxr() : AglShaderProfile(D_FE_00136828) {}
    virtual void Load();
};
class AglShaderProfile_PrimNoTxr : public AglShaderProfile {
public:
    AglShaderProfile_PrimNoTxr() : AglShaderProfile(D_FE_00136830) {}
    virtual void Load();
};
}

namespace Shader_Diffuse {
class AglShaderProfile_Diffuse : public AglShaderProfile {
public:
    AglShaderProfile_Diffuse() : AglShaderProfile(D_FE_00136840) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Decal {
class AglShaderProfile_Decal : public AglShaderProfile {
public:
    AglShaderProfile_Decal() : AglShaderProfile(D_FE_00136848) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_EnvMapS {
class AglShaderProfile_EnvMapS : public AglShaderProfile {
public:
    AglShaderProfile_EnvMapS() : AglShaderProfile(D_FE_00136A28) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SelfLight {
class AglShaderProfile_SelfLight : public AglShaderProfile {
public:
    AglShaderProfile_SelfLight() : AglShaderProfile(D_FE_00136B70) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_TextureWarp {
class AglShaderProfile_TextureWarp : public AglShaderProfile {
public:
    AglShaderProfile_TextureWarp() : AglShaderProfile(D_FE_00136CC0) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_ScreenWarp {
class AglShaderProfile_ScreenWarp : public AglShaderProfile {
public:
    AglShaderProfile_ScreenWarp() : AglShaderProfile(D_FE_00136E70) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Water {
class AglShaderProfile_Water : public AglShaderProfile {
public:
    AglShaderProfile_Water() : AglShaderProfile(D_FE_00136F28) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_AngleIndex {
class AglShaderProfile_AngleIndex : public AglShaderProfile {
public:
    AglShaderProfile_AngleIndex() : AglShaderProfile(D_FE_00137050) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Outline {
class AglShaderProfile_Outline : public AglShaderProfile {
public:
    AglShaderProfile_Outline() : AglShaderProfile(D_FE_00137258) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Particle {
class AglShaderProfile_Particle : public AglShaderProfile {
public:
    AglShaderProfile_Particle() : AglShaderProfile(D_FE_00137440) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_GeoParticle {
class AglShaderProfile_GeoParticle : public AglShaderProfile {
public:
    AglShaderProfile_GeoParticle() : AglShaderProfile(D_FE_00137458) {}
    virtual void Load();
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SprParticle {
class AglShaderProfile_SprParticle : public AglShaderProfile {
public:
    AglShaderProfile_SprParticle() : AglShaderProfile(D_FE_00137500) {}
    virtual void Load();
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_Shadow {
class AglShaderProfile_Shadow : public AglShaderProfile {
public:
    AglShaderProfile_Shadow() : AglShaderProfile(D_FE_00137528) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
};
}

namespace Shader_SAC_Skinned {
class AglShaderProfile_SAC_Skinned : public AglShaderProfile {
public:
    AglShaderProfile_SAC_Skinned() : AglShaderProfile(D_FE_00137530) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_Environment {
class AglShaderProfile_SAC_Environment : public AglShaderProfile {
public:
    AglShaderProfile_SAC_Environment() : AglShaderProfile(D_FE_00137558) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_Prop {
class AglShaderProfile_SAC_Prop : public AglShaderProfile {
public:
    AglShaderProfile_SAC_Prop() : AglShaderProfile(D_FE_001377A8) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_LitProp {
class AglShaderProfile_SAC_LitProp : public AglShaderProfile {
public:
    AglShaderProfile_SAC_LitProp() : AglShaderProfile(D_FE_001377B8) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_FastProp {
class AglShaderProfile_SAC_FastProp : public AglShaderProfile {
public:
    AglShaderProfile_SAC_FastProp() : AglShaderProfile(D_FE_001377C8) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_EnvMap {
class AglShaderProfile_SAC_EnvMap : public AglShaderProfile {
public:
    AglShaderProfile_SAC_EnvMap() : AglShaderProfile(D_FE_001377D8) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_Panorama {
class AglShaderProfile_SAC_Panorama : public AglShaderProfile {
public:
    AglShaderProfile_SAC_Panorama() : AglShaderProfile(D_FE_00137A18) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

namespace Shader_SAC_Particle {
class AglShaderProfile_SAC_Particle : public AglShaderProfile {
public:
    AglShaderProfile_SAC_Particle() : AglShaderProfile(D_FE_00137A28) {}
    virtual void Load();
    virtual int Serialize(AglMaterial *material, IFF::Material::Header &header);
    virtual AglShader *SelectShader(AglMaterial *material, AglSubMeshRenderParams &params);
};
}

/* The compiler generates this function for the static objects below; the label
   gives it the name of the unit.  */
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_FE_0C1398");

namespace Shader_Debug {
AglShaderProfile_Debug g_aglShader_Debug;
}
namespace Shader_Primitive {
AglShaderProfile_PrimTxr g_aglShader_PrimTxr;
AglShaderProfile_PrimNoTxr g_aglShader_PrimNoTxr;
}
namespace Shader_Diffuse {
AglShaderProfile_Diffuse g_aglShader_Diffuse;
}
namespace Shader_Decal {
AglShaderProfile_Decal g_aglShader_Decal;
}
namespace Shader_EnvMapS {
AglShaderProfile_EnvMapS g_aglShader_EnvMapS;
}
namespace Shader_SelfLight {
AglShaderProfile_SelfLight g_aglShader_SelfLight;
}
namespace Shader_TextureWarp {
AglShaderProfile_TextureWarp g_aglShader_TextureWarp;
}
namespace Shader_ScreenWarp {
AglShaderProfile_ScreenWarp g_aglShader_ScreenWarp;
}
namespace Shader_Water {
AglShaderProfile_Water g_aglShader_Water;
}
namespace Shader_AngleIndex {
AglShaderProfile_AngleIndex g_aglShader;
}
namespace Shader_Outline {
AglShaderProfile_Outline g_aglShader;
}
namespace Shader_Particle {
AglShaderProfile_Particle g_aglShader_Particle;
}
namespace Shader_GeoParticle {
AglShaderProfile_GeoParticle g_aglShader_GeoParticle;
}
namespace Shader_SprParticle {
AglShaderProfile_SprParticle g_aglShader_SprParticle;
}
namespace Shader_Shadow {
AglShaderProfile_Shadow g_aglShader;
}
namespace Shader_SAC_Skinned {
AglShaderProfile_SAC_Skinned g_aglShader;
}
namespace Shader_SAC_Environment {
AglShaderProfile_SAC_Environment g_aglShader;
}
namespace Shader_SAC_Prop {
AglShaderProfile_SAC_Prop g_aglShader;
}
namespace Shader_SAC_LitProp {
AglShaderProfile_SAC_LitProp g_aglShader;
}
namespace Shader_SAC_FastProp {
AglShaderProfile_SAC_FastProp g_aglShader;
}
namespace Shader_SAC_EnvMap {
AglShaderProfile_SAC_EnvMap g_aglShader;
}
namespace Shader_SAC_Panorama {
AglShaderProfile_SAC_Panorama g_aglShader;
}
namespace Shader_SAC_Particle {
AglShaderProfile_SAC_Particle g_aglShader;
}
