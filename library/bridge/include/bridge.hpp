
#pragma once

// ----------------------------------------------------------------------

#include <memory>
#include <vector>

// ----------------------------------------------------------------------

#include "threepp/threepp.hpp"
#include "rigidbody.hpp"
#include "particle.hpp"

// ----------------------------------------------------------------------

namespace TPP = threepp;

// ----------------------------------------------------------------------

namespace BRD
{
    // ----------------------------------------------------------------------

    struct Match {
        std::shared_ptr<BOB::Thing> physics_thing;  // RigidBody or Particle
        std::shared_ptr<TPP::Mesh> mesh;   
    };  // could be a pair, but then we would need to include <utility> and use std::pair<>

    // ----------------------------------------------------------------------

    static std::vector<Match> bindings_;  // efficient ? maybe a std::unordered_map would be better, but then we would need to include <unordered_map> and use std::unordered_map<>

    inline void MakeMatch(std::shared_ptr<BOB::Thing> physics_thing, 
                     std::shared_ptr<TPP::Mesh> mesh) 
    {
        bindings_.push_back(Match{physics_thing, mesh});
    }

    inline void UpdateBindings() {
        for (const auto& binding : bindings_) {
            const BOB::Vector3<float>& position = binding.physics_thing->getPosition();
            binding.mesh->position.set(position.getX(), position.getY(), position.getZ());
        }
    }

    // ----------------------------------------------------------------------

}
