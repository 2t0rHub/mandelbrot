#pragma once

#include <SFML/Graphics.hpp>
#include <complex>

class Engine {
public:
  Engine(int dimension, int maxIterations);
  void run();

private:
  void processEvents();
  void update();
  void render();

  void generateMandelbrot();
  int mandelbrot(std::complex<double> c);
  sf::Color getColor(int iter);

  sf::RenderWindow m_window;
  sf::Image m_image;
  sf::Texture m_texture;
  sf::Sprite m_sprite;

  const int m_dimension;
  const int m_maxIterations;

  double m_minX, m_maxX, m_minY, m_maxY;

  bool m_needRedraw = true; // Empezamos necesitando dibujar
};