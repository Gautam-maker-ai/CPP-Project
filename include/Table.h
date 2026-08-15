#ifndef TABLE_H
#define TABLE_H
#include<vector>
#include<string>
#include "Row.h"
class Table
{
    private:
            std::vector<Row> rows;
            std::vector<std::string> columns;
    public:
           void insert(const std::vector<std::string>& values);
           void display();
           void deleteRow(const std::string &id);
           void updateRow(const std::string& column, const std::string& newValue, const std::string& whereColumn, const std::string& whereValue);
           void saveToFile(const std::string &tableName);
           void loadFromFile(const std::string &tableName);
           void setColumns(const std::vector<std::string>& cols);
           std::vector<std::string> getColumns() const;
           std::vector<Row> getRows() const;
           void displayWhere(const std::string &columnnName,const std::string &value);
           int getRowCount() const;
           void search(const std::string &keyword);
           void orderBy(const std::string &columnName);
           void displayLimit(int limit);
           size_t getColumnCount() const;
           bool primaryKeyExists(const std::string &id) const;
           int countRows() const;
           std::string maxValue(const std::string &columnName);
           std::string minValue(const std::string &columnName);
           double avgValue(const std::string &columnName);
};
#endif