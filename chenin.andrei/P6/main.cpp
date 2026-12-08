#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "composite-shape.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"
#include "shape.hpp"
#include "triangle.hpp"
namespace chenin
{
  void isoScale(CompositeShape &composite, const point_t &anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t b1 = composite.getFrameRect().pos;
    composite.move(anchor);
    const point_t b2 = composite.getFrameRect().pos;
    composite.scale(k);
    composite.move(k * (b1.x - b2.x), k * (b1.y - b2.y));
  }
  void printReport(const CompositeShape &composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const Shape &shape = composite.at(i);
      const double area = shape.getArea();
      const rectangle_t frame = shape.getFrameRect();
      std::cout << "Shape #" << i << ": area=" << area;
      std::cout << ", frame=(w=" << frame.width << ", h=" << frame.height;
      std::cout << ", pos=(" << frame.pos.x << ", " << frame.pos.y << "))\n";
    }
    const rectangle_t total_frame = composite.getFrameRect();
    std::cout << "Total area=" << composite.getArea() << "\n";
    std::cout << "Total frame=(w=" << total_frame.width;
    std::cout << ", h=" << total_frame.height;
    std::cout << ", pos=(" << total_frame.pos.x;
    std::cout << ", " << total_frame.pos.y << "))\n";
  }
}
int main()
{
  const double RECT_W = 4.0;
  const double RECT_H = 2.0;
  const chenin::point_t RECT_POS{1.0, 1.0};
  const double TRI_X2 = 3.0;
  const double TRI_Y3 = 4.0;
  const chenin::point_t RUB_IN_POS{1.0, 0.0};
  const double RUB_R_IN = 1.0;
  const double RUB_R_OUT = 5.0;
  try
  {
    chenin::CompositeShape composite;
    composite.append(chenin::Rectangle(RECT_W, RECT_H, RECT_POS));
    composite.append(chenin::Rubber(RUB_IN_POS, RUB_R_IN, {0.0, 0.0}, RUB_R_OUT));
    composite.add(1, chenin::Triangle({0.0, 0.0}, {TRI_X2, 0.0}, {0.0, TRI_Y3}));
    std::cout << "--- BEFORE ---\n";
    chenin::printReport(composite);
    chenin::point_t anchor{0.0, 0.0};
    double k = 0.0;
    if (!(std::cin >> anchor.x >> anchor.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    chenin::isoScale(composite, anchor, k);
    std::cout << "--- AFTER ---\n";
    chenin::printReport(composite);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
