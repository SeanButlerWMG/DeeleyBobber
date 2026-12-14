#pragma once

#include <vector>
#include <memory>
#include <algorithm>

#include "thing.hpp"
#include "particle.hpp"
#include "vector.hpp"

namespace BOB {

    // ------------------------------------------------------------

    class AbstractParticleForceGenerator {
        
        public:
            AbstractParticleForceGenerator() = default;
            virtual ~AbstractParticleForceGenerator() = default;

            virtual void applyForceTo(
                    std::shared_ptr<BOB::Particle> particle, 
                    float deltaTime) = 0;
    };

    // ------------------------------------------------------------

    class ParticleGravityForce : public AbstractParticleForceGenerator 
    {
        //
        // gravity is a force that is proportional to the properties of the environment
        // so it should exist outside of the particle
        //

        public:
            ParticleGravityForce() = default;
            virtual ~ParticleGravityForce() = default;

            void applyForceTo(
                std::shared_ptr<BOB::Particle> particle, 
                [[maybe_unused]] float deltaTime) override 
            {

                if ( particle->is_grounded_ == true )
                {
                    return;
                }

                if (particle->getMass() <= BOB::Particle::MIN_MASS_) 
                {
                    return;
                }   

                // gravity is an acceleration, so the force is F = m * g
                particle->addForce(gravity_ * particle->getMass());
            }

        const BOB::Vector3<float> gravity_ = BOB::Vector3<float>(0.0f, -9.81f, 0.0f);
    };

    // ------------------------------------------------------------

    class ParticleDragForce : public AbstractParticleForceGenerator {

        //
        // drag is a force that is proportional to the object itself (shape etc) and the properties of the environment
        // so it should exist outside of the particle 
        // 

        public:
            ParticleDragForce(float k1 = 0.01f, float k2 = 0.01f) 
            : k1_(k1)
            , k2_(k2) 
            {
            }

            virtual ~ParticleDragForce() = default;


            void applyForceTo( std::shared_ptr<BOB::Particle> particle, 
                                    [[maybe_unused]] float deltaTime) override 
            {

                Vector3<float> force = particle->getVelocity();
                float speed = force.length();

                // not moving: no drag (and normalising a zero vector would divide by zero)
                if (speed <= 0.0f) {
                    return;
                }

                float dragCoefficient = (k1_ * speed) + (k2_ * speed * speed);

                force.normalise();
                force = force * -dragCoefficient;

                particle->addForce(force);
            }

        float k1_;
        float k2_;
    };




    // ------------------------------------------------------------


    // class ParticleSpringForce : public AbstractParticleForceGenerator {
    //     public:
    //         ParticleSpringForce();
    // };


    // class ParticleAnchoredSpringForce : public AbstractParticleForceGenerator {
    //     public:
    //         ParticleAnchoredSpringForce();
    // };


    // class ParticleBouyantForce : public AbstractParticleForceGenerator {
    //     public:
    //         ParticleBouyantForce();
    // };

    // class ParticleTensionForce : public AbstractParticleForceGenerator {
    //     public:
    //         ParticleTensionForce();
    // };

    // ------------------------------------------------------------

    class ParticleForceRegistry {
        public:
            ParticleForceRegistry() = default;
            ~ParticleForceRegistry() = default;

            void add(std::shared_ptr<BOB::Particle> particle, 
                        std::shared_ptr<BOB::AbstractParticleForceGenerator> force) {
                registry_.push_back(std::make_pair(particle, force));
            }

            // removes every entry that pairs this particle with this force generator
            void remove(const std::shared_ptr<BOB::Particle>& particle, 
                        const std::shared_ptr<BOB::AbstractParticleForceGenerator>& force) {
                registry_.erase(
                    std::remove_if(registry_.begin(), registry_.end(),
                        [&](const auto& entry) {
                            return entry.first == particle && entry.second == force;
                        }),
                    registry_.end());
            }

            void clear() {
                registry_.clear();
            }

            void updateForces(float deltaTime) 
            {
                for (auto& entry : registry_) 
                {
                    std::shared_ptr<BOB::Particle> particle = entry.first;
                    std::shared_ptr<BOB::AbstractParticleForceGenerator> force = entry.second;

                    force->applyForceTo(particle, deltaTime);
                }
            }
        
            private:
            std::vector<std::pair<std::shared_ptr<BOB::Particle>, std::shared_ptr<BOB::AbstractParticleForceGenerator>>> registry_;  // maybe there is a more efficient containers

    };

    // ------------------------------------------------------------

}