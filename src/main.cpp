#include "threepp/threepp.hpp"
#include "rigidbody.hpp"

namespace TPP = threepp;

int main() {

    TPP::Canvas canvas("DeeleyBobber", {{"aa", 4}});
    TPP::GLRenderer renderer(canvas);
    renderer.setClearColor(TPP::Color::white);
    
    auto scene = TPP::Scene::create();

    auto camera = TPP::PerspectiveCamera::create(60, canvas.aspect(), 0.1f, 100.f);
    camera->position.set(0, 1.5f, 4);

    TPP::OrbitControls controls(*camera, canvas);

    scene->add(TPP::AmbientLight::create(0xffffff, 0.4f));
    auto light = TPP::DirectionalLight::create(0xffffff, 1.f);
    light->position.set(3, 5, 2);
    scene->add(light);

    auto cube = TPP::Mesh::create(
            TPP::BoxGeometry::create(0.5f, 0.5f, 0.5f),
            TPP::MeshPhongMaterial::create({{"color", TPP::Color::orange}}));
    scene->add(cube);

    scene->add(TPP::GridHelper::create(20, 40));

    scene->fog = TPP::Fog(TPP::Color::white, 2.5f, 15.0f);

    canvas.onWindowResize([&](TPP::WindowSize size) {
        camera->aspect = size.aspect();
        camera->updateProjectionMatrix();
        renderer.setSize(size);
    });

    BOB::RigidBody rigidBody = BOB::RigidBody(1.0f, 
            BOB::Vector3<float>(0.0f, 0.0f, 0.0f), 
            BOB::Vector3<float>(0.0f, 0.0f, 0.0f));
            
    // BOB::Force gravity = BOB::Force(0.0f, -9.81f, 0.0f);


    TPP::Clock clock;
    canvas.animate([&] {
        const float dt = clock.getDelta();
        cube->rotation.x += 0.5f * dt;
        cube->rotation.y += 0.8f * dt;


        // rigidBody.applyForce(gravity);
        rigidBody.update(dt);

        renderer.render(*scene, *camera);
    });

    return 0;
}
