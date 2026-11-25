#include "TicketSystem.hxx"
#include <iostream>

namespace TicketSystem {

Ticket::Ticket(std::string_view event, std::string_view owner, float price,
               TicketType type)
    : event_{event}, owner_{owner}, price_{}, type_(type),
      status_(Status::Active) {
  initPrice(price);
}

void Ticket::print() {
  std::cout << "-----------------------------" << std::endl;
  std::cout << "Event: " << event_ << std::endl;
  std::cout << "Owner: " << owner_ << std::endl;
  std::cout << "Type: " << typeToString() << std::endl;
  std::cout << "Price: " << price_ << std::endl;
  std::cout << "Status: " << statusToString() << std::endl;
  std::cout << "-----------------------------" << std::endl;
}

void Ticket::initPrice(float price) {
  switch (type_) {
  case TicketType::STANDARD:
    price_ = price;
    break;

  case TicketType::REDUCED:
    price_ = price / 2;
    break;

  case TicketType::VIP:
    price_ = price * 2;
    break;
  }
}

std::string_view Ticket::typeToString() {

  // no breaks bc theyre useless after returning anyway
  switch (type_) {
  case TicketType::STANDARD:
    return "Standard";

  case TicketType::REDUCED:
    return "Reduced";

  case TicketType::VIP:
    return "VIP";
  }

  return {};
}

std::string_view Ticket::statusToString() {

  // no breaks bc theyre useless after returning anyway
  switch (status_) {
  case Status::Active:
    return "Active";

  case Status::Cancelled:
    return "Cancelled";

  case Status::Used:
    return "Used";
  }

  return {};
}

} // namespace TicketSystem
