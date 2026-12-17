#pragma once

#include <utility/Angle3.h>

#include <common/aglShaderProgramArchive.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>

enum LayerID : int;
enum UnitID : int;

class BgRenderer
{
    SEAD_SINGLETON_DISPOSER(BgRenderer)
    // sInstance                                  Address: 0x101DAFE8

public:
    static void initializeShader(agl::ShaderProgramArchive* archive, sead::Heap* heap);

    // Course prepare: shader programs, GPU buffers, heap scratch (param is heap or 0 for default).
    // Address: 0x0268F7F0
    void initialize(u32 param);

public:
    BgRenderer();
    ~BgRenderer();

    void drawActorBgUnit(LayerID layer, UnitID unit, const sead::Vector3f& pos, const Angle3& rot, const sead::Vector3f& scale);
};
