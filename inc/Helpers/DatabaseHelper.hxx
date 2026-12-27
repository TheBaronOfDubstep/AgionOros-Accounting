#pragma once

#include <memory>
#include <string>
#include <sqlite3.h>
#include "__safeguards.hxx"

using Connection = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;

namespace AgionOros::Helpers
{
    class DatabaseHelper
    {
        public:
            static DatabaseHelper* Open(const std::string& username);
            int CreateAndPopulateIfEmpty();            
            void RunSqlFile(const std::string&);
            sqlite3* db(void);

        private:
            std::string ledgersSqlFile;
            std::string journalSqlFile;
            std::string postingSqlFile;
            std::string accountsSqlFile;
            std::string budgetsSqlFile;
            std::string triggersSqlFile;
            std::string seedsSqlFile;

            explicit DatabaseHelper(Connection db) noexcept;

            Connection _db;
    };
}