#include "engine.hpp"
#include <SFML/Window/Event.hpp>

Engine::Engine(int dimension, int maxIterations)
    : m_dimension(dimension), m_maxIterations(maxIterations),
      m_window(sf::VideoMode(dimension, dimension), "Mandelbrot Zoom"),
      m_minX(-2.5), m_maxX(1.0), m_minY(-1.0), m_maxY(1.0) {
  m_image.create(m_dimension, m_dimension, sf::Color::Black);
}

void Engine::run() {
  /* Game Loop for the Image */
  while (m_window.isOpen()) {
    processEvents();
    update();
    render();
  }
}

void Engine::processZoom(sf::Event const &event) {
  /* Zooms in (or out) towards a given point in the plane */
  double zoomFactor = (event.mouseWheelScroll.delta > 0) ? 0.8 : 1.25;

  double mouseX = event.mouseWheelScroll.x;
  double mouseY = event.mouseWheelScroll.y;

  double cx = m_minX + mouseX * (m_maxX - m_minX) / m_dimension;
  double cy = m_minY + mouseY * (m_maxY - m_minY) / m_dimension;

  double width = (m_maxX - m_minX) * zoomFactor;
  double height = (m_maxY - m_minY) * zoomFactor;

  m_minX = cx - width / 2.0;
  m_maxX = cx + width / 2.0;
  m_minY = cy - height / 2.0;
  m_maxY = cy + height / 2.0;

  m_needRedraw = true;
}

void Engine::processEvents() {
  /* Processes every kind of event in the Game Loop */
  sf::Event event;
  while (m_window.pollEvent(event)) {
    if (event.type == sf::Event::Closed)
      m_window.close();

    if (event.type == sf::Event::MouseWheelScrolled) {
      // Process the zoom
      processZoom(event);
    }
  }
}

void Engine::update() {
  /* Redraw the canvas if needed */
  if (m_needRedraw) {
    generateMandelbrot();
    m_texture.loadFromImage(m_image);
    m_sprite.setTexture(m_texture);
    m_needRedraw = false;
  }
}

void Engine::render() {
  m_window.clear();
  m_window.draw(m_sprite);
  m_window.display();
}

void Engine::generateMandelbrot() {
  /* Generates the mandelbrot fractal in a
   * specific region of the complex plane */

#pragma omp parallel for
  for (int px = 0; px < m_dimension; px++) {
    for (int py = 0; py < m_dimension; py++) {
      double cx = m_minX + px * (m_maxX - m_minX) / m_dimension;
      double cy = m_minY + py * (m_maxY - m_minY) / m_dimension;
      std::complex<double> c(cx, cy);
      int iter = mandelbrot(c);
      m_image.setPixel(px, py, getColor(iter));
    }
  }
}

int Engine::mandelbrot(std::complex<double> c) {
  /* Calculates the Mandelbrot sequence for a given pixel (c) */
  int iter = 0;
  std::complex<double> z = {0.0, 0.0};
  while (iter < m_maxIterations && abs(z) < 2.0) {
    z = z * z + c;
    iter++;
  }
  // iter = number of iterations until the function diverges
  return iter;
}

sf::Color Engine::getColor(int iter) {
  /* Computes the color of a specific pixel based on if the Mandelbrot sequence
   * for that pixel diverged or not.  */
  if (iter == m_maxIterations)
    return sf::Color::Black;
  return sf::Color(0, iter * 255 / m_maxIterations, 32);
}