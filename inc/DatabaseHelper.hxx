#pragma once

#include <memory>
#include <string>
#include <sqlite3.h>
#include "__safeguards.hxx"

namespace AgionOros::Helpers
{
    class DatabaseHelper
    {
        public:
            static DatabaseHelper Open(const std::string& username);
            int PopulateIfEmpty();

        private:
            std::string ledgersSqlFile;
            std::string journalSqlFile;
            std::string postingSqlFile;
            std::string accountsSqlFile;
            std::string budgetsSqlFile;
            std::string triggersSqlFile;
            std::string seedsSqlFile;
            using Connection = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;

            explicit DatabaseHelper(Connection db) noexcept;

            Connection _db;
    };
}