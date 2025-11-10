#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <complex>

class Engine {
public:
  Engine(int dimension, int maxIterations);
  void run();

private:
  // Main functionalities
  void update();
  void render();
  void processEvents();
  void processZoom(sf::Event const &event);

  // Helpers
  void generateMandelbrot();
  int mandelbrot(std::complex<double> c);
  sf::Color getColor(int iter);

  // Attributes
  sf::RenderWindow m_window;
  sf::Image m_image;
  sf::Texture m_texture;
  sf::Sprite m_sprite;

  const int m_dimension;
  const int m_maxIterations;

  double m_minX, m_maxX, m_minY, m_maxY;

  bool m_needRedraw = true;
};