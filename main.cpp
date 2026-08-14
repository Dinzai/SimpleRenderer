#include "SDL_Wrapper.h"
#include "Cube.h"

int main()
{
    SGL::Scene scene;

    SGL::Mat4 projection;
    projection = projection.Projection(90, WIDTH, HEIGHT);
    scene.SetProjection(projection);  

    Model* redCube = scene.AddObject();
    redCube->SetColor(200,100,100);
    redCube->transform.SetPosition(0.0, 0.0, 2.0);

    Model* blueCube = scene.AddObject();
    blueCube->SetColor(100,200,100);
    blueCube->transform.SetPosition(1, -0.5, 1.0);
    
    float angle = 0.0f;
    
    scene.Loop([&]()
    {        
        angle += 0.0001;

        redCube->transform.SetRotation(0, angle, 0);

        
    });
}