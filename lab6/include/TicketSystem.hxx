#ifndef TICKET_SYSTEM_HPP_
#define TICKET_SYSTEM_HPP_

#include <string>

namespace TicketSystem {

/*
 * @brief type of the ticket
 *
 * STANDARD leaves the price as is
 * REDUCED makes the price 50% cheaper
 * VIP makes the price double
 *
 */
enum class TicketType { STANDARD, REDUCED, VIP };

namespace discount_type {
inline constexpr struct percentage {
} percentage_t;

inline constexpr struct fixed {
} fixed_t;

} // namespace discount_type

/*
 * @brief Ticket to some kind of event tied to an owner
 *
 */
class Ticket {
public:
  /*
   * @brief Constructor
   *
   * @param event The event the ticket is to
   * @param owner The owner of the ticket
   * @param price Original price of the ticket, can be modified with diffrent
   * TicketType values in the type param
   * @param type The type of the ticket, affects the real ticket price
   *
   */
  Ticket(std::string_view event, std::string_view owner, float price,
         TicketType type);
  /* @brief Prints info about the ticket to the console
   *
   * Prints:
   *  - event
   *  - owner
   *  - type (Standard | Reduced | VIP)
   *  - price (including the type of the ticket and the discounts)
   *  - status (Active | Used | Cancelled)
   *
   */
  void print();

  /*
   * @brief Applies a discount of the specified percentage
   *
   * Subtracts the percentage of price from the price not sets it to said
   * percentage
   *
   * @param type Type used to decide on the overload during compile time
   * @param percentage The percentage to reduce by eg.: 10.0 - 10% discount
   *
   */
  void applyDiscount(discount_type::percentage type, float percentage);

  /*
   * @brief Applies a discount of the specified amount
   *
   * Subtracts the amount from the price not sets to it
   *
   * @param type Type used to decide on the overload during compile time
   * @param percentage The amount to reduce by
   *
   */
  void applyDiscount(discount_type::fixed type, float amount);

  /*
   * @brief Uses the ticket
   *
   */
  void use();

  /*
   * @brief Cancels the ticket
   *
   */
  void cancel();

private:
  void initPrice(float price);

  std::string_view typeToString();
  std::string_view statusToString();

  std::string event_;
  std::string owner_;
  float price_;
  TicketType type_;
  enum class Status { Active, Used, Cancelled } status_;
};

//------------------------------------------------------------------
// Short methods to inline:
// -----------------------------------------------------------------

inline void Ticket::applyDiscount(discount_type::percentage, float percentage) {
  price_ -= price_ * (percentage / 100);
}

inline void Ticket::applyDiscount(discount_type::fixed, float amount) {
  price_ -= amount;
}

inline void Ticket::use() {
  if (status_ == Status::Active)
    status_ = Status::Used;
}

inline void Ticket::cancel() {
  if (status_ == Status::Active)
    status_ = Status::Cancelled;
}

} // namespace TicketSystem

#endif
