#ifndef EVENT_QUEUE_HXX_
#define EVENT_QUEUE_HXX_

#include <array>
#include <cstddef>
#include <string_view>
#include <vector>

namespace init {

/*
 * @brief used to specify initial state of EventQueue
 */
constexpr inline class WithCapacity {
} with_capacity_t;

} // namespace init

namespace EventSystem {

class EventQueue;

/*
 * @brief holds all data about the event
 */
struct Event {

  /*
   * @brief specifies the type of the event
   */
  enum class EventType {
    KeyPressed,
    MouseMoved,
    MouseClicked,
    KeyReleased,
  } event_type;

  std::size_t id;

  /*
   * @brief Data about the input that caused the event
   */
  struct InputData {
    std::array<float, 2> mouse_pos;
    std::array<float, 2> position_d;
    std::size_t key;

    InputData(const std::array<float, 2> &mouse_pos,
              const std::array<float, 2> &position_d, std::size_t key)
        : mouse_pos{mouse_pos}, position_d{position_d}, key{key} {}

    InputData() = default;
  } input_data;

  std::size_t timestamp;

private:
  std::string_view event_type_to_string();
  void print();
  friend class EventQueue;
};

/*
 * @brief queue that manages events with a double buffer approach
 */
class EventQueue {
public:
  /*
   * @brief constructor ig
   */
  EventQueue(init::WithCapacity, std::size_t capacity);

  /*
   * @brief pushes a new event to the queue
   */
  void push(const Event &event);

  /*
   * @brief swaps buffers
   */
  void swap();

  /*
   * @brief consumes an event from the working buffer
   *
   * @returns true if consumed an event, false if no events to cunsume
   *
   */
  bool consume_next();

  /*
   * @brief getter for the total amount of events
   *
   * @returns the total amount of events
   */
  std::size_t total_size();

  /*
   * @brief getter for the consumer buffer event count
   *
   * @returns the consummer buffer event count
   */
  std::size_t consumer_size();

private:
  std::vector<Event> events1_{};
  std::vector<Event> events2_{};
  std::size_t total_{};
  std::size_t begin_{};
};

} // namespace EventSystem

#endif
