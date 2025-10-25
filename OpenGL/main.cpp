#include "Application.h"
#include "Random.h"

int main()
{
	Application* app = new Application("Learn OpenGL");
	app->Run();
	delete app;
	return 0;
}