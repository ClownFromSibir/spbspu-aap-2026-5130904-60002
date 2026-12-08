#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include "shape.hpp"
namespace chenin
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}
  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    shapes_ = new Shape *[other.size_];
    capacity_ = other.size_;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      try
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
      catch (...)
      {
        clear();
        delete[] shapes_;
        shapes_ = nullptr;
        capacity_ = 0;
        throw;
      }
    }
  }
  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }
  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }
  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      CompositeShape temp(std::move(other));
      swap(temp);
    }
    return *this;
  }
  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }
  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }
  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    if (size_ == capacity_)
    {
      const std::size_t INITIAL_CAPACITY = 2;
      const std::size_t GROWTH_FACTOR = 2;
      const std::size_t new_cap = (capacity_ == 0) ? INITIAL_CAPACITY : capacity_ * GROWTH_FACTOR;
      reserve(new_cap);
    }
    Shape *cloned = shape.clone();
    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = cloned;
    ++size_;
  }
  Shape &CompositeShape::first()
  {
    return at(0);
  }
  const Shape &CompositeShape::first() const
  {
    return at(0);
  }
  Shape &CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }
  const Shape &CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }
  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }
  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }
  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }
  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }
  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    shapes_[size_] = nullptr;
  }
  void CompositeShape::dropFirst()
  {
    remove(0);
  }
  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(size_ - 1);
  }
  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
      shapes_[i] = nullptr;
    }
    size_ = 0;
  }
  std::size_t CompositeShape::size() const
  {
    return size_;
  }
  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
  void CompositeShape::reserve(std::size_t new_cap)
  {
    if (new_cap <= capacity_)
    {
      return;
    }
    Shape **new_shapes = new Shape *[new_cap];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_cap;
  }
  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape **new_shapes = new Shape *[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }
  std::size_t CompositeShape::capacity() const
  {
    return capacity_;
  }
  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += shapes_[i]->getArea();
    }
    return total;
  }
  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const double MID_DIV = 2.0;
    const rectangle_t first_rect = shapes_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / MID_DIV;
    double max_x = first_rect.pos.x + first_rect.width / MID_DIV;
    double min_y = first_rect.pos.y - first_rect.height / MID_DIV;
    double max_y = first_rect.pos.y + first_rect.height / MID_DIV;
    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t rect = shapes_[i]->getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / MID_DIV);
      max_x = std::max(max_x, rect.pos.x + rect.width / MID_DIV);
      min_y = std::min(min_y, rect.pos.y - rect.height / MID_DIV);
      max_y = std::max(max_y, rect.pos.y + rect.height / MID_DIV);
    }
    const point_t center{(min_x + max_x) / MID_DIV, (min_y + max_y) / MID_DIV};
    return {max_x - min_x, max_y - min_y, center};
  }
  void CompositeShape::move(const point_t &pos)
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }
  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }
  void CompositeShape::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t b1 = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(center);
      const point_t b2 = shapes_[i]->getFrameRect().pos;
      shapes_[i]->scale(k);
      shapes_[i]->move(k * (b1.x - b2.x), k * (b1.y - b2.y));
    }
  }
  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
}
