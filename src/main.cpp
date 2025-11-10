#include "engine.hpp"

int main() {
  constexpr int dimension = 600;
  constexpr int maxIterations = 200;

  Engine engine(dimension, maxIterations);
  engine.run();

  return 0;
}
