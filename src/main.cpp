#include "threepp/threepp.hpp"
#include "rigidbody.hpp"
#include "particle.hpp"
#include "bridge.hpp"
#include "forces.hpp"

#include <iostream>
#include <random>

namespace TPP = threepp;

int main() {


    //
    // This is setting up the sceene, camera, renderer etc. Its not super important to the physics simulation, but it is important to see what is going on.
    // 
    TPP::Canvas canvas("DeeleyBobber", {{"aa", 4}});
    TPP::GLRenderer renderer(canvas);
    renderer.setClearColor(TPP::Color::white);
    
    auto scene = TPP::Scene::create();

    auto camera = TPP::PerspectiveCamera::create(60, canvas.aspect(), 0.1f, 100.f);
    camera->position.set(0.0f, 1.5f, 2.0f);

    TPP::OrbitControls controls(*camera, canvas);

    scene->add(TPP::AmbientLight::create(0xffffff, 0.4f));
    auto light = TPP::DirectionalLight::create(0xffffff, 1.f);
    light->position.set(3, 5, 2);
    scene->add(light);
    scene->add(TPP::GridHelper::create(10, 10, 0x888888, 0x444444));
    scene->fog = TPP::Fog(TPP::Color::white, 2.5f, 15.0f);

    //
    // Here is the stuff that we are going to be working with.  
    // We will create a bunch of cubes and a bunch of particles and link them together via the bridge.
    //

    std::vector<std::shared_ptr<TPP::Mesh>> meshes;
    static const int P = 500;
    for (int i = 0; i < P; ++i) {

        auto mesh = TPP::Mesh::create(
                TPP::SphereGeometry::create(0.0525f, 16, 16),   // size of a snooker ball
                TPP::MeshPhongMaterial::create({{"color", TPP::Color::orange}}));

        meshes.push_back(mesh);
        scene->add(mesh);
    }

    canvas.onWindowResize([&](TPP::WindowSize size) {
            camera->aspect = size.aspect();
            camera->updateProjectionMatrix();
            renderer.setSize(size);
        });

    //
    // Create a bunch of particles (for physics sim (BOB) and set an intial force on them
    //
    std::vector<std::shared_ptr<BOB::Particle>> particles;

    BOB::ParticleForceRegistry particle_force_registry;


    // random float generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(-2.0f, 2.0f);
    
    for (int i = 0; i < P; ++i) {
        auto particlePtr = std::make_shared<BOB::Particle>(0.142f,  // mass of a snooker ball
                        BOB::Vector3<float>(dis(gen), 0.0f, dis(gen)) );  // random initial

        particles.push_back(particlePtr);
    }


    //
    // We have 10 of each, but we need to store them separately and link them via the bridge
    //
    for ( int i = 0; i < meshes.size(); ++i) {
        BRD::MakeMatch(particles[i], meshes[i]);
    }


    //
    // For each particle lets give them some forces...
    //
    // one shared generator of each kind is enough - they hold no per-particle state
    auto particle_gravity_force = std::make_shared<BOB::ParticleGravityForce>();
    auto particle_drag_force    = std::make_shared<BOB::ParticleDragForce>(0.01f, 0.002f);

    for(const auto& particlePtr : particles) 
    {
        particle_force_registry.add(particlePtr, particle_gravity_force);
        particle_force_registry.add(particlePtr, particle_drag_force);
    }

    //
    // give them a kick in the y direction to start with
    //
    std::uniform_real_distribution<float> kick(0.8f, 1.0f);

    for(const auto& particlePtr : particles) 
    {
        BOB::Vector3<float>launch(0.0f, kick(gen), 0.0f);
        std::cout << "launch: " << launch.getX() << ", " << launch.getY() << ", " << launch.getZ() << std::endl;
        particlePtr->addImpulse(launch);        
    }

    //
    // The per frame loop for threejs is a little differernt than other frameworks
    //

    TPP::Clock clock;
    canvas.animate([&] {
        const float dt = clock.getDelta();

        //
        // integrate the physics for each particle 
        //

        // accumulate this frame's forces from every registered generator
        particle_force_registry.updateForces(dt);

        for(const auto& particlePtr : particles) 
        {
            particlePtr->integrateForces(dt);
            particlePtr->clearForces();
        }


        const float rest_speed  = 3.0f * 9.81f * dt;    // speed gravity can add in ~3 frames

        //
        // Special Case to keep things near camera - fall below y=0, bounce them with some loss of energy
        //
        for(const auto& particlePtr : particles) 
        {
            if ( particlePtr->position_.getY() < 0.0f ) {

                // std::cout << "hit: " << particlePtr->position_.getX() << ", "  << particlePtr->position_.getY() << ", "  << particlePtr->position_.getZ() << " -- " << particlePtr->velocity_.length() << std::endl;

                particlePtr->position_.setY(0.0f);                

                if ( fabsf(particlePtr->velocity_.getY()) < rest_speed )
                {
                    particlePtr->velocity_.setY(0.0f);                
                    particlePtr->is_grounded_ = true;
                }
                else
                {
                    particlePtr->velocity_.setY(particlePtr->velocity_.getY() * -0.75f);
                }
            }
        }


        //
        // Update the positions of the visuaals to match the particles
        //
        BRD::UpdateBindings();
        renderer.render(*scene, *camera);

    });

    return 0;
}
