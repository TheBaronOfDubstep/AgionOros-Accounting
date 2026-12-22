#pragma once

#include <string>
#include <cstdint>

namespace Accounting {
  class Transaction {
  private:
    std::string _description;
    int64_t _amount = 0;
    long _id = 0;
    int64_t _timestamp;

  public:
    std::string get_description();
    int64_t get_amount();
    long get_id();
    int64_t get_timestamp();

    void set_description(std::string value);
    void set_amount(int64_t value);
    void set_timestamp(int64_t value);
  };
}
