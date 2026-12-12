#include "AnimFeatureGuardPatch.hpp"

#ifdef __APPLE__
#include "Red/AnimGraphInstance.hpp"

#include <atomic>
#include <cstring>

namespace
{
// Entry: `ldr x8, [x2]; cbz x8, <ret>; stp x28, x27, [sp, #-0x50]!; stp x24, x23, [sp, #0x10]`.
constexpr uint32_t ApplyFeatureEntry[] = {0xF9400048, 0xB4001168, 0xA9BB6FFC, 0xA9015FF8};

// The unchecked read at +0x1B8 (x20 = instance): `ldr x8, [x20, #0x28]; ldrb w8, [x8, #0x10]`.
constexpr uintptr_t ApplyFeatureReadOffset = 0x1B8;
constexpr uint32_t ApplyFeatureRead[] = {0xF9401688, 0x39404108};

constexpr uintptr_t GraphOffset = 0x20;
constexpr uintptr_t VariablesOffset = 0x28;

constexpr uint32_t MaxLoggedSkips = 20;
std::atomic<uint32_t> s_skipCount{0};
}
#endif

void App::AnimFeatureGuardPatch::OnBootstrap()
{
#ifdef __APPLE__
    const auto address = decltype(Raw::AnimGraphInstance::ApplyFeature)::GetAddress();
    if (!address)
    {
        LogWarning("Anim feature guard is not applied, the address is not available for this game version.");
        return;
    }

    if (std::memcmp(reinterpret_cast<const void*>(address), ApplyFeatureEntry, sizeof(ApplyFeatureEntry)) != 0 ||
        std::memcmp(reinterpret_cast<const void*>(address + ApplyFeatureReadOffset), ApplyFeatureRead,
                    sizeof(ApplyFeatureRead)) != 0)
    {
        LogWarning("Anim feature guard is not applied, expected code was not found.");
        return;
    }

    if (!Hook<Raw::AnimGraphInstance::ApplyFeature>(&OnApplyFeature))
    {
        LogWarning("Anim feature guard is not applied, the hook could not be attached.");
        return;
    }

    LogInfo("Anim feature guard is successfully applied.");
#endif
}

void App::AnimFeatureGuardPatch::OnApplyFeature(void* aInstance, Red::CName aName,
                                                Red::Handle<Red::ISerializable>* aFeature, Red::CName aTypeName)
{
#ifdef __APPLE__
    const auto instance = reinterpret_cast<uintptr_t>(aInstance);
    if (instance && aFeature && *aFeature && !*reinterpret_cast<void**>(instance + VariablesOffset))
    {
        if (++s_skipCount <= MaxLoggedSkips)
        {
            try
            {
                const auto hasGraph = *reinterpret_cast<void**>(instance + GraphOffset) != nullptr;
                LogWarning("Skipped anim feature {:016x} ({:016x}) for a graph instance without variables (graph={}).",
                           aName.hash, aTypeName.hash, hasGraph);
            }
            catch (...)
            {
            }
        }
        return;
    }

    Raw::AnimGraphInstance::ApplyFeature(aInstance, aName, aFeature, aTypeName);
#endif
}
