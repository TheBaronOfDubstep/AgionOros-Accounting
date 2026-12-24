#include <string>
#include <cstdint>
#include "AgionOros/Accounting/Transaction"

using namespace AgionOros::Accounting;

long Transaction::get_id() {
  return this->_id;
};

int64_t Transaction::get_timestamp() {
  return this->_timestamp;
};

int64_t Transaction::get_amount() {
  return this->_amount;
};

std::string Transaction::get_description() {
  return this->_description;
};

void Transaction::set_timestamp(int64_t value) {
  this->_amount = value;
};

void Transaction::set_amount(int64_t value) {
  this->_amount = value;
};

void Transaction::set_description(std::string value) {
  this->_description = value;
};
