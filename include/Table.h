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
           void displayColumn();
           void deleteRow(const std::string &column,const std::string &op,const std::string &value);
           void updateRow(const std::string& column, const std::string& newValue, const std::string& whereColumn,const std::string& op, const std::string& whereValue);
           void saveToFile(const std::string &tableName);
           void loadFromFile(const std::string &tableName);
           void setColumns(const std::vector<std::string>& cols);
           std::vector<std::string> getColumns() const;
           std::vector<Row> getRows() const;
           void displayWhere(const std::string &columnnName,const std::string &op, const std::string &value);
           void displayWhereMultiple(const std::string &columnName1, const std::string &op1, const std::string &value1, const std::string &logic, const std::string &columnName2, const std::string &op2, const std::string &value2);
           int getRowCount() const;
           void search(const std::string &keyword);
           void orderBy(const std::string &columnName, const std::string &order);
           void displayLimit(int limit);
           size_t getColumnCount() const;
           bool primaryKeyExists(const std::string &id) const;
           int countRows() const;
           std::string maxValue(const std::string &columnName);
           std::string minValue(const std::string &columnName);
           double avgValue(const std::string &columnName);
           void displayColumns(const std::vector<std::string>& selectedColumns);
           void displayDistinct(const std::string &column);
           void displayGroupBy(const std::string &column);
           void deleteWhereMultiple(const std::string &column1, const std::string &op1, const std::string &value1, const std::string &logic, const std::string &column2, const std::string &op2, const std::string &value2);
           void selectAdvanced(const std::vector<std::string>& selectedColumns, const std::string& whereColumn, const std::string& op, const std::string& whereValue, const std::string& orderColumn, const std::string& order, int limit);
           void truncate();
           bool addColumn(const std::string& columnName);
           bool dropColumn(const std::string& columnName);
           void describe() const;
};
#endif