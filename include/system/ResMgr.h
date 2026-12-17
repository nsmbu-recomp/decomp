#pragma once

#include <container/seadStrTreeMap.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadSZSDecompressor.h>

class ResMgr
{
    // sInstance    Address: 0x101E7D94
    SEAD_SINGLETON_DISPOSER(ResMgr)

protected:
    class ResHolder : public sead::IDisposer
    {
    public:
        ResHolder(const sead::SafeString& key, sead::ArchiveRes* archive);

        ~ResHolder() override
        {
            ResMgr::instance()->remove(mKey);
        }

        const sead::SafeString& getKey() const
        {
            return mKey;
        }
        
        sead::ArchiveRes* getArchiveRes() const
        {
            return mArchiveRes;
        }

    private:
        sead::FixedSafeString<32>   mKey;
        sead::ArchiveRes*           mArchiveRes;

        friend class ResMgr;
    };
    static_assert(sizeof(ResHolder) == 0x40);

    class CourseArchiveResHolder : public sead::IDisposer
    {
    public:
        CourseArchiveResHolder(sead::ArchiveRes* archive);

        // Address: 0x029D414C
        // Clears ResMgr::mCourseArchiveRes at instance+0x10 (same slot as loadCourseResPack).
        ~CourseArchiveResHolder() override
        {
            ResMgr::instance()->mCourseArchiveRes = nullptr;
        }

    private:
        sead::ArchiveRes*   mArchiveRes;

        friend class ResMgr;
    };
    static_assert(sizeof(CourseArchiveResHolder) == 0x14);

public:
    ResMgr();

public:
    // Address: 0x029D3150
    // Cafe SafeString arg layout (GHS): +0 = mStringTop (cstr EA), +4 = vtable EA
    // (retail uses 0x100B703C; slot +0x14 is assureTermination nop 0x024C1018).
    // Not Itanium (vtable-first). Mid-session reload: null instance+0x10 first;
    // pass a real heap (heap=0 often null on scripting guest_call).
    bool loadCourseResPack(const sead::SafeString& level_name, sead::Heap* heap);

    bool isCourseArchiveResLoaded() const
    {
        return mCourseArchiveRes != nullptr;
    }

    sead::ArchiveRes* getCourseArchiveRes() const
    {
        return mCourseArchiveRes;
    }

    // Address: 0x029D33EC
    void* getFileFromCourseArchiveRes(const sead::SafeString& filename, u32* length = nullptr) const;

public:
    bool loadArchiveRes(const sead::SafeString& key, const sead::SafeString& archive_path, sead::Heap* heap, bool decompress);

    bool isArchiveResLoaded(const sead::SafeString& key) const;

    // Address: 0x029D3CA0
    sead::ArchiveRes* getArchiveRes(const sead::SafeString& key) const;

    void* getFileFromArchiveRes(const sead::SafeString& key, const sead::SafeString& filename, u32* length = nullptr) const;
    void* getFileFromArchiveRes(sead::ArchiveRes* archive, const sead::SafeString& filename, u32* length = nullptr) const;

    // Address: 0x029D3D48
    bool unload(const sead::SafeString& key);

public:
    void add(const sead::SafeString& key, sead::ArchiveRes* archive, sead::Heap* heap);
    // Address: 0x029D3FE4
    void remove(const sead::SafeString& key);

protected:
    sead::ArchiveRes* loadCourseResPackImpl_(const sead::SafeString& level_name, const sead::SafeString& archive_path, sead::Heap* heap, bool decompress);

    static sead::ArchiveRes* loadArchiveResImpl_(const sead::SafeString& archive_path, sead::Heap* heap, sead::Decompressor* decompressor);
    static sead::ArchiveRes* loadArchiveResImpl_(const sead::SafeString& archive_path, sead::Heap* heap);

    // Address: 0x029D338C
    static void* getFileFromArchiveResImpl_(sead::ArchiveRes* archive, const sead::SafeString& filename, u32* length);

protected:
    sead::ArchiveRes*                           mCourseArchiveRes;
    sead::FixedStrTreeMap<32, ResHolder*, 256>  mResHolderTreeMap;
    sead::SZSDecompressor*                      mSZSDecompressor;
};
static_assert(sizeof(ResMgr) == 0x442C);
