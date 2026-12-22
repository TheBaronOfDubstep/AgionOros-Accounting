#include <iostream>
#include "Transaction.h"

using namespace std;
using namespace Accounting;

int main(void) {
  Transaction* trans = new Transaction();
  trans->set_description("test description");
  trans->set_amount(93382);

  cout << "testing Transaction implementation: " << endl;
  cout << "\tExpected amount: 93382, got " << trans->get_amount() << endl;
  cout << "\tExpected description: \"test description\", got \"" << trans->get_description() << "\"" << endl;
  
  return 0;
}
