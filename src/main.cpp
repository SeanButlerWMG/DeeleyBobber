#include "threepp/threepp.hpp"

using namespace threepp;

int main() {

    Canvas canvas("DeeleyBobber", {{"aa", 4}});
    GLRenderer renderer(canvas);
    renderer.setClearColor(Color::aliceblue);

    auto scene = Scene::create();

    auto camera = PerspectiveCamera::create(60, canvas.aspect(), 0.1f, 100.f);
    camera->position.set(0, 1.5f, 4);

    OrbitControls controls(*camera, canvas);

    scene->add(AmbientLight::create(0xffffff, 0.4f));
    auto light = DirectionalLight::create(0xffffff, 1.f);
    light->position.set(3, 5, 2);
    scene->add(light);

    auto cube = Mesh::create(
            BoxGeometry::create(1, 1, 1),
            MeshPhongMaterial::create({{"color", Color::orange}}));
    scene->add(cube);

    scene->add(GridHelper::create(10, 10));

    canvas.onWindowResize([&](WindowSize size) {
        camera->aspect = size.aspect();
        camera->updateProjectionMatrix();
        renderer.setSize(size);
    });

    Clock clock;
    canvas.animate([&] {
        const float dt = clock.getDelta();
        cube->rotation.x += 0.5f * dt;
        cube->rotation.y += 0.8f * dt;

        renderer.render(*scene, *camera);
    });

    return 0;
}
