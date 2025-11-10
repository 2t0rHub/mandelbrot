#include <SFML/Graphics.hpp>
#include <complex>
#include <iostream>
#include <stdexcept>

#include <SFML/Graphics.hpp>
#include <complex>
#include <iostream>
#include <stdexcept>
#include <string>

struct MandelbrotOptions {
  int dimension = 500;
  int maxIterations = 100;
  std::string filename = "";
};

MandelbrotOptions parseArguments(int argc, char *argv[]) {
  MandelbrotOptions opts;

  try {
    if (argc > 1) {
      opts.dimension = std::stoi(argv[1]);
      if (opts.dimension <= 0)
        throw std::invalid_argument("Dimension must be > 0.");
    }
    if (argc > 2) {
      opts.maxIterations = std::stoi(argv[2]);
      if (opts.maxIterations <= 0)
        throw std::invalid_argument("Max iterations must be > 0.");
    }
    if (argc > 3) {
      opts.filename = argv[3];
      if (opts.filename.empty())
        throw std::invalid_argument("Filename cannot be empty.");
    }
  } catch (const std::invalid_argument &e) {
    throw std::runtime_error(
        std::string("Argument error: ") + e.what() +
        "\nUsage: ./mandelbrot [dimension] [max-iterations] [image-name]");
  } catch (const std::out_of_range &e) {
    throw std::runtime_error(std::string("Number too large: ") + e.what());
  }

  return opts;
}

int mandelbrot(std::complex<double> c, int maxIterations) {
  int iter = 0;
  std::complex<double> z = {0.0, 0.0};
  while (iter < maxIterations && abs(z) < 2.0) {
    z = z * z + c;
    iter++;
  }
  return iter;
}

sf::Color getColor(int iter, int maxIterations) {
  if (iter == maxIterations)
    return sf::Color::Black;
  return sf::Color(0, iter * 255 / maxIterations, 0);
}

int main(int argc, char *argv[]) {
  MandelbrotOptions opts;

  try {
    opts = parseArguments(argc, argv);
  } catch (const std::runtime_error &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  // Create window
  sf::RenderWindow window(sf::VideoMode(opts.dimension, opts.dimension),
                          "Mandelbrot");

  sf::Image image;
  image.create(opts.dimension, opts.dimension, sf::Color::Black);

  double minX = -2.5, maxX = 1.0;
  double minY = -1.0, maxY = 1.0;

  // Generate fractal
  for (int px = 0; px < opts.dimension; px++) {
    for (int py = 0; py < opts.dimension; py++) {
      double cx = minX + px * (maxX - minX) / opts.dimension;
      double cy = minY + py * (maxY - minY) / opts.dimension;
      std::complex<double> c(cx, cy);
      int iter = mandelbrot(c, opts.maxIterations);
      image.setPixel(px, py, getColor(iter, opts.maxIterations));
    }
  }

  // Save image only if filename is provided
  if (!opts.filename.empty()) {
    if (image.saveToFile(opts.filename))
      std::cout << "Image saved as " << opts.filename << "\n";
    else
      std::cerr << "Error saving image.\n";
  }

  sf::Texture texture;
  texture.loadFromImage(image);
  sf::Sprite sprite(texture);

  // Window loop
  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed)
        window.close();
    }
    window.clear();
    window.draw(sprite);
    window.display();
  }
}
