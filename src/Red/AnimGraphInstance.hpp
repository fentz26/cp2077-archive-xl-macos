#pragma once

namespace Raw::AnimGraphInstance
{
// Applies one queued anim feature to an anim graph instance (macOS only).
constexpr auto ApplyFeature = Core::RawFunc<
    /* addr = */ Red::AddressLib::AnimGraphInstance_ApplyFeature,
    /* type = */ void (*)(void* aInstance, Red::CName aName, Red::Handle<Red::ISerializable>* aFeature,
                          Red::CName aTypeName)>();
}
