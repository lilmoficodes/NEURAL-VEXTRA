#include "main.h"
int main() {
	Engine* NeuralVextra = new Engine();
	NeuralVextra->Init();
	NeuralVextra->Run();
	NeuralVextra->Shutdown();
	delete NeuralVextra;
	return 0;
}