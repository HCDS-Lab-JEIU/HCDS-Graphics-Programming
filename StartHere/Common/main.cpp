#include <iostream>

int main()
{
    // x, y, red, green, blue
    float vertex[] = {0.0f, 0.7f, 1.0f, 0.46f, 0.42f};
    const auto stride = sizeof(vertex);
    std::cout << "Vertex stride = " << stride << " bytes\n";
    return 0;
}
