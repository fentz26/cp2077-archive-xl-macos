#pragma once

#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Core/Logging/LoggingAgent.hpp"

namespace App
{
// macOS only. The engine applies queued anim features to an anim graph instance without checking that the
// instance has its variables (+0x28), while it does check before applying queued variable values. When a
// workspot such as the mirror starts, its feature can reach the animated component of a hair that was just
// equipped and has no graph yet, and the game crashes reading address 0x10. This skips the feature in that state.
class AnimFeatureGuardPatch
    : public Core::Feature
    , public Core::HookingAgent
    , public Core::LoggingAgent
{
protected:
    void OnBootstrap() override;

    static void OnApplyFeature(void* aInstance, Red::CName aName, Red::Handle<Red::ISerializable>* aFeature,
                               Red::CName aTypeName);
};
}
