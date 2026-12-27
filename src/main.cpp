#include <pwd.h>
#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <sys/stat.h>
#include "Helpers/DatabaseHelper.hxx"
#include "Helpers/ArgumentChainHelper.hxx"
#include "Helpers/ArgumentChainElement.hxx"
#include "Helpers/WorkerFactory.hxx"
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
        helper->CreateAndPopulateIfEmpty();

        ArgumentChainElement* arguments = ArgumentChainHelper::CreateArgumentChain(argc, argv);
        const auto worker = WorkerFactory::CreateFromArguments(arguments, helper->db());
        const auto result = worker->Run();
    
        delete arguments;
        delete worker;
        delete helper;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
