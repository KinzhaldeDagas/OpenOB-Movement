#pragma once

#include "Oblivion.hpp"

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>

namespace legstuff {

struct SlowfallSource {
    std::uint32_t sourceId = 0;
    float magnitude = 0.0f;
    float terminalSpeed = 250.0f; // Controller units; falling is negative velocity Z.
    std::uint32_t flags = 0;
};

struct ClimbingSource {
    std::uint32_t sourceId = 0;
    float magnitude = 0.0f;
    float climbSpeed = 160.0f; // Controller units.
    std::uint32_t flags = 0;
};

struct GroundedWalkSource {
    std::uint32_t sourceId = 0;
    float magnitude = 1.0f;
    float walkDesiredSpeed = 0.0f; // Controller/Havok desired velocity units; 0 keeps vanilla unless a scale applies.
    float runDesiredSpeed = 0.0f;  // Controller/Havok desired velocity units; 0 keeps vanilla unless a scale applies.
    float walkScale = 1.0f;        // Multiplies Oblivion's already skill-scaled desired vector when below 1.
    float runScale = 1.0f;         // Multiplies Oblivion's already skill-scaled desired vector when below 1.
    bool useOpenMWMovementSpeeds = false;
    bool realLifeSpeed = false;
    std::uint32_t flags = 0;
};

struct JumpSource {
    std::uint32_t sourceId = 0;
    float magnitude = 1.0f;
    float jumpHeightScale = 1.0f;
    float jumpImpulseCap = 0.0f;
    std::uint32_t flags = 0;
};

struct EffectiveSlowfall {
    bool active = false;
    float magnitude = 0.0f;
    float terminalSpeed = 250.0f;
    std::uint32_t flags = 0;
};

struct EffectiveClimbing {
    bool active = false;
    float magnitude = 0.0f;
    float climbSpeed = 160.0f;
    std::uint32_t flags = 0;
};

struct EffectiveGroundedWalk {
    bool active = false;
    float magnitude = 0.0f;
    float walkDesiredSpeed = 0.0f;
    float runDesiredSpeed = 0.0f;
    float walkScale = 1.0f;
    float runScale = 1.0f;
    bool useOpenMWMovementSpeeds = false;
    bool realLifeSpeed = false;
    std::uint32_t flags = 0;
};

struct EffectiveJump {
    bool active = false;
    float magnitude = 0.0f;
    float jumpHeightScale = 1.0f;
    float jumpImpulseCap = 0.0f;
    std::uint32_t flags = 0;
};

struct EffectiveDisciplines {
    EffectiveSlowfall slowfall;
    EffectiveClimbing climbing;
    EffectiveGroundedWalk groundedWalk;
    EffectiveJump jump;
};

class DisciplineRegistry {
public:
    void setSlowfall(std::uintptr_t actor, const SlowfallSource& source);
    void clearSlowfall(std::uintptr_t actor, std::uint32_t sourceId);
    void setClimbing(std::uintptr_t actor, const ClimbingSource& source);
    void clearClimbing(std::uintptr_t actor, std::uint32_t sourceId);
    void setGroundedWalk(std::uintptr_t actor, const GroundedWalkSource& source);
    void clearGroundedWalk(std::uintptr_t actor, std::uint32_t sourceId);
    void setJump(std::uintptr_t actor, const JumpSource& source);
    void clearJump(std::uintptr_t actor, std::uint32_t sourceId);
    void clearActor(std::uintptr_t actor);

    EffectiveDisciplines effectiveFor(std::uintptr_t actor) const;

private:
    struct ActorState {
        std::vector<SlowfallSource> slowfall;
        std::vector<ClimbingSource> climbing;
        std::vector<GroundedWalkSource> groundedWalk;
        std::vector<JumpSource> jump;
    };

    std::unordered_map<std::uintptr_t, ActorState> actors_;
};

DisciplineRegistry& registry();

void onPostStateUpdate(tes::BhkCharacterController* proxy);
void onPostStateFinalWriteback(tes::BhkCharacterController* proxy);
void onDesiredVectorReady(tes::BhkCharacterController* proxy);
void beginAnimationMovementExtraction(tes::Actor* actor, tes::ActorAnimData* animData);
void endAnimationMovementExtraction(tes::ActorAnimData* animData);
bool onFallImpactGuard(tes::BhkCharacterController* proxy, tes::Actor* actor);

} // namespace legstuff
