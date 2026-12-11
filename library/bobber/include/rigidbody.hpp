#pragma once

#include "Thing.hpp"
#include "Vector.hpp"

namespace BOB {

    class RigidBody : public Thing {
    public:
        explicit RigidBody(float mass, 
                const BOB::Vector3<float>& position = BOB::Vector3<float>(0.0f, 0.0f, 0.0f),
                const BOB::Vector3<float>& velocity= BOB::Vector3<float>(0.0f, 0.0f, 0.0f))
        : mass_(mass)
        , position_(position)
        , velocity_(velocity) 
        {
        }

        // void applyForce(float deltaTime, const BOB::Vector3<float>& force) {
        //     // F = m * a => a = F / m
        //     const BOB::Vector3<float> acceleration = force / mass_;
        //     velocity_ += acceleration * deltaTime;
        // }

        // void update(float deltaTime) {
        //     position_ += (velocity_ * deltaTime);
        // }

        virtual const BOB::Vector3<float> & getPosition()  { return position_; }
        virtual const BOB::Vector3<float> & getVelocity()  { return velocity_; }

        float mass_;
        BOB::Vector3<float> position_;
        BOB::Vector3<float> velocity_;
    };

}


