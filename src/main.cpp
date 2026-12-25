#include <pwd.h>
#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <sys/stat.h>
#include "DatabaseHelper.hxx"
#include "ArgumentChainHelper.hxx"
#include "ArgumentChainElement.hxx"
#include "__safeguards.hxx"

using namespace std;
using namespace AgionOros::Helpers;

int main(int argc, char* argv[]) 
{
  umask(077);
  const auto* user = getpwuid(geteuid());

  if (!user)
    return EXIT_FAILURE;

  try
  {
    auto helper = DatabaseHelper::Open(user->pw_name);
    helper.PopulateIfEmpty();
  }
  catch(const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return EXIT_FAILURE;
  }

  ArgumentChainElement* arguments = ArgumentChainHelper::CreateArgumentChain(argc, argv);

  delete arguments;
  return EXIT_SUCCESS;
}
