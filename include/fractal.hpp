#pragma once
#include <SFML/Graphics.hpp>

class Fractal {
public:
  // Constructor
  Fractal(int width, int height);

  // Mandelbrot function
  int mandelbrot(int x, int y, int maxIterations);

  // Generate the fractal
  void generate(double minRe, double maxRe, double minIm, double maxIm,
                int maxIterations);

  // Getters
  sf::Image const &getImage() const { return image; }

private:
  int width;
  int height;
  sf::Image image;
};