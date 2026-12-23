#include <iostream>
#include <filesystem>
#include <string>
#include <pwd.h>
#include <unistd.h>
#include <cstdlib>
#include "AgionOros/Accounting/Transaction"

using namespace std;
using namespace Accounting;

int main(int argc, char* argv[]) 
{
  const auto* user = getpwuid(geteuid());

  if (!user)
    return EXIT_FAILURE;

  const std::string path = std::string(ACCOUNTING_DBDIR) + "/" + user->pw_name + ".db";
  
  if (!std::filesystem::exists(path)) 
  {
    // todo: create database
  }
  else 
  {
    // Open existing database
  }

  return EXIT_SUCCESS;
}
