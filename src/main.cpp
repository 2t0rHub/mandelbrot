#include "engine.hpp"

int main() {
  constexpr int dimension = 800;
  constexpr int maxIterations = 100;

  Engine engine(dimension, maxIterations);
  engine.run();

  return 0;
}
