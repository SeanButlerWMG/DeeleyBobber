#pragma once

#include "thing.hpp"
#include "vector.hpp"

namespace BOB {

    class Particle : public Thing {

    public:

        static constexpr float MIN_MASS_ = 0.000f;
        // static constexpr float MIN_VEL_ = 0.001f;
        static constexpr float MAX_MASS_ = 1'000'000.0f;
        

        explicit Particle(float mass, 
                const BOB::Vector3<float>& position = BOB::Vector3<float>(0.0f, 0.0f, 0.0f),
                const BOB::Vector3<float>& velocity= BOB::Vector3<float>(0.0f, 0.0f, 0.0f))
        : mass_(mass)
        , inverse_mass_(1.0f / mass)
        , position_(position)
        , velocity_(velocity)
        , is_grounded_(false)
        {
        }

        void setMass(float mass) {
            mass_ = mass;
            inverse_mass_ = 1.0f / mass;
        }


        float getMass() {
            return mass_;
       }


        // --------------------------------------------------

        void addImpulse(const BOB::Vector3<float>& j) {
            velocity_ += j * inverse_mass_;
            is_grounded_ = false;
        }

        //
        // We accumulate multiple forces over a single frame in one place, could be from multiple different source, so we use an accumulator to store the resultant force, and then apply it once per frame
        // TODO: could be a separate class?

        BOB::Vector3<float>  resultant_force_;

        void addForce(const BOB::Vector3<float>& f) 
        {
            resultant_force_ += f;
        }

        void integrateForces(float deltaTime) 
        {
            BOB::Vector3<float> tmp_acceleration_ = acceleration_ + (resultant_force_ * inverse_mass_);
            velocity_ += tmp_acceleration_ * deltaTime;

            position_ += velocity_ * deltaTime;
        }

        void clearForces() {
            resultant_force_ = BOB::Vector3<float>(0.0f, 0.0f, 0.0f);
        }

        // --------------------------------------------------


        // void move(float deltaTime) {
        //     position_ += (velocity_ * deltaTime);
        // }

        virtual const BOB::Vector3<float>& getPosition() { return position_; };
        const BOB::Vector3<float>& getVelocity() { return velocity_; };

        BOB::Vector3<float> position_;
        BOB::Vector3<float> velocity_;
        BOB::Vector3<float> acceleration_;
        

        bool is_grounded_;

    private:
        float mass_;
        float inverse_mass_;

    };

}


