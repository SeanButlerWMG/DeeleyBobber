#pragma once

#include "Thing.hpp"
#include "Vector.hpp"

namespace BOB {

    class Particle : public Thing {
    public:
        explicit Particle(float mass, 
                const BOB::Vector3<float>& position = BOB::Vector3<float>(0.0f, 0.0f, 0.0f),
                const BOB::Vector3<float>& velocity= BOB::Vector3<float>(0.0f, 0.0f, 0.0f))
        : mass_(mass)
        , position_(position)
        , velocity_(velocity) 
        {
        }

        void applyForce(float deltaTime, const BOB::Vector3<float>& force) {
            // F = m * a => a = F / m
            acceleration_ += force / mass_;
            velocity_ += acceleration_ * deltaTime;
        }

        void update(float deltaTime) {
            position_ += (velocity_ * deltaTime);
        }

        virtual const BOB::Vector3<float>& getPosition() { return position_; };
        const BOB::Vector3<float>& getVelocity() { return velocity_; };

        float mass_;
        BOB::Vector3<float> position_;
        BOB::Vector3<float> velocity_;
        BOB::Vector3<float> acceleration_;
        
    };

}


