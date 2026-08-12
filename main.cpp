#include "SDL_Wrapper.h"
#include "Cube.h"

int main()
{
    SGL::Scene scene;

    Model cube;

    scene.AddObject(&cube);

    SGL::Mat4 projection;
    projection = projection.Projection(90, WIDTH, HEIGHT);
    
    cube.transform.SetPosition(0.0, 0.0, 2.0);

    float angle = 0.0f;

    scene.Loop([&]()
    {        
        angle += 0.0001;

        cube.transform.SetRotation(0, angle, 0);

        scene.finalMatrix = projection * cube.transform.GetMatrix(); 
    });
}