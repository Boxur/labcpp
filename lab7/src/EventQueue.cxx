#include "EventQueue.hxx"
#include <iostream>

namespace EventSystem {

std::string_view Event::event_type_to_string() {
  switch (event_type) {
  case EventType::KeyPressed:
    return "KeyPressed";

  case EventType::KeyReleased:
    return "KeyReleased";

  case EventType::MouseMoved:
    return "MouseMoved";

  case EventType::MouseClicked:
    return "MouseClicked";

  default:
    return "Unknown Event";
  }
}

void Event::print() {
  std::cout << "Type: " << event_type_to_string() << std::endl;
  std::cout << "Device ID: " << id << std::endl;

  std::cout << "Mouse position: (" << input_data.mouse_pos[0] << ", "
            << input_data.mouse_pos[1] << ")" << std::endl;

  std::cout << "Mouse delta: (" << input_data.position_d[0] << ", "
            << input_data.position_d[1] << ")" << std::endl;

  std::cout << "Key code: " << input_data.key << std::endl;
  std::cout << "Timestamp: " << timestamp << std::endl << std::endl;
}

EventQueue::EventQueue(init::WithCapacity, std::size_t capacity) {
  events1_.reserve(capacity);
  events2_.reserve(capacity);
}

void EventQueue::push(const Event &event) {
  events2_.push_back(event);
  ++total_;
}

void EventQueue::swap() {
  std::swap(events1_, events2_);

  events2_.clear();
  begin_ = 0;
}

bool EventQueue::consume_next() {
  if (begin_ >= events1_.size())
    return false;

  events1_[begin_++].print();

  --total_;

  return true;
}

std::size_t EventQueue::total_size() { return total_; }

std::size_t EventQueue::consumer_size() { return events1_.size() - begin_; }

} // namespace EventSystem
