#ifndef DATABASE_H
#define DATABASE_H
#include<string>
#include<vector>
#include <unordered_map>
#include "Storage.h"
#include "Table.h"
class Database
{
    private:
            Storage storage;
            std::unordered_map<std::string, Table> tables;
    public:
           void createTable(const std::string& tableName, const std::vector<std::string>& columns);
           void insert(const std::string& tableName, const std::vector<std::string> &values);
           void select(const std::string& tableName);
           void showTables();
           void deleteRecord(const std::string& tableName,const std::string& id);
           void updateRecord(const std::string& tableName,
           const std::string& column,
           const std::string& newValue,
           const std::string& whereColumn,
           const std::string& whereValue);
           void loadTable(const std::string &tableName);
           void selectWhere(const std::string &tableName, const std::string &columnName, const std::string &value);
           void countRecords(const std::string &tableName);
           void searchRecord(const std::string &tableName, const std::string &keyword);
           void orderBy(const std::string &tableName, const std::string &columnName);
           void selectLimit(const std::string &tableName, int limit);
           size_t getColumnCount(const std::string &tableName);
           bool primaryKeyExists(const std::string &tableName, const std::string &id);
           void countSQL(const std::string &tableName);
           void maxSQL(const std::string &tableName,const std::string &column);
           void minSQL(const std::string &tableName,const std::string &column);
           void avgSQL(const std::string &tableName,const std::string &column);
           void saveMetadata();
           void loadMetadata();
           Database();
};
#endif