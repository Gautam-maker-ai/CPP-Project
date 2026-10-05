#include "..\include\Database.h"
#include "..\include\Storage.h"
#include <iostream>
#include <fstream>
using namespace std;

//CREATE
void Database::createTable(const string &tableName, const vector<string> &cols)
{
    if (tables.find(tableName) != tables.end())
    {
        cout << "Table Already exists!\n";
        return;
    }
    tables[tableName] = Table();
    tables[tableName].setColumns(cols);
    storage.saveTable(tableName, tables[tableName].getColumns(), tables[tableName].getRows());
    saveMetadata();
    cout << "Table " << tableName << " created Successfully:\n";
}

//INSERT
void Database::insert(const string &tableName, const vector<string> &values)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "\nTables does not exist";
        return;
    }
    it->second.insert(values);
    storage.saveTable(tableName, it->second.getColumns(), it->second.getRows());
}

//SELECT
void Database::select(const string &tableName)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "\nTable does not exist";
        return;
    }
    it->second.display();
}
void Database::selectColumns(const string &tableName, const vector<string> &columns)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "\nTable does not exist\n";
        return;
    }
    it->second.displayColumns(columns);
}
void Database::selectWhere(const string &tableName, const string &columnName, const string &op, const string &value)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Tables not found:\n";
        return;
    }
    it->second.displayWhere(columnName, op, value);
}
void Database::selectWhereMultiple(const string &tableName,const string &column1,const string &op1,const string &value1,const string &logic,const string &column2,const string &op2,const string &value2)
{
    auto it = tables.find(tableName);

    if (it == tables.end())
    {
        cout << "Table does not exist\n";
        return;
    }

    it->second.displayWhereMultiple(column1, op1, value1, logic, column2, op2, value2);
}
void Database::selectLimit(const string &tableName, int limit)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Table not found\n";
        return;
    }
    it->second.displayLimit(limit);
}
void Database::selectDistinct(const string &tableName,const string &column)
{
    if (tables.find(tableName) == tables.end())
    {
        cout << "Table not found\n";
        return;
    }

    tables[tableName].displayDistinct(column);
}
void Database::selectGroupBy(const string &tableName, const string &column)
{
    if (tables.find(tableName) == tables.end())
    {
        cout << "Tables not found\n";
        return;
    }
    tables[tableName].displayGroupBy(column);
}

//SELECT ADVANCED
void Database::selectAdvanced(const string& tableName, const vector<string>& selectedColumns, const string& whereColumn, const string& op, const string& whereValue, const string& orderColumn, const string& order, int limit)
{
    auto it = tables.find(tableName);
    if(it == tables.end())
    {
        cout << "Table Does Not Exist\n";
        return;
    }
    it->second.selectAdvanced(selectedColumns, whereColumn, op, whereValue, orderColumn, order, limit);
}

//SHOW
void Database::showTables()
{
    if (tables.empty())
    {
        cout << " No Tables found\n";
        return;
    }
    cout << "Tables In Dashboard\n";
    cout << "------------------\n";
    for (const auto &table : tables)
    {
        cout << table.first << endl; 
    }
}
void Database::showColumn(const string &tableName)
{
    if (tables.find(tableName) == tables.end())
    {
        cout << "Table not found\n";
        return;
    }
    tables[tableName].displayColumn();
}

//DELETE
void Database::deleteRecord(const string &tableName,const string &column,const string &op,const string &value)
{
    auto it = tables.find(tableName);

    if (it == tables.end())
    {
        cout << "Table Does Not Exist\n";
        return;
    }

    it->second.deleteRow(column, op, value);
    storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
}
void Database::deleteWhereMultiple(const string &tableName, const string &column1, const string &op1, const string &value1, const string &logic, const string &column2, const string &op2, const string &value2)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Table Does Not Exist\n";
        return;
    }
    it->second.deleteWhereMultiple(column1, op1, value1, logic, column2, op2, value2);
    storage.saveTable(tableName, it->second.getColumns(), it->second.getRows());
}

//UPDATE
void Database::updateRecord(const string &tableName, const string &column, const string &newValue, const string &whereColumn, const string &op, const string &whereValue)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Tables does not exist\n";
        return;
    }
    it->second.updateRow(column, newValue, whereColumn, op, whereValue);
    storage.saveTable(tableName, it->second.getColumns(), it->second.getRows());
}

//LOAD
void Database::loadTable(const string &tableName)
{
    vector<string> columns;
    vector<vector<string>> rows;
    if (!storage.loadTable(tableName, columns, rows))
    {
        cout << "Table " << tableName << " not found.\n";
        return;
    }
    Table table;
    table.setColumns(columns);
    for (const auto &rowValues : rows)
    {
        table.insert(rowValues);
    }
    tables[tableName] = table;
    cout << "Table " << tableName << " loaded successfully.\n";
}

//SEARCH
void Database::searchRecord(const string &tableName, const string &keyword)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Tables Does Not Exist\n";
        return;
    }
    it->second.search(keyword);
}

//ORDERBY
void Database::orderBy(const string &tableName, const string &columnName, const string &order)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Table Does Not Exist\n";
        return;
    }
    it->second.orderBy(columnName, order);
    storage.saveTable(tableName, it->second.getColumns(), it->second.getRows());
}

//COUNT
void Database::countRecords(const string &tableName)
{
    auto it = tables.find(tableName);

    if (it == tables.end())
    {
        cout << "Table Not Found\n";
        return;
    }
    cout << "Total Records : " << it->second.getRowCount() << endl;
}

//ADVANCED
size_t Database::getColumnCount(const string &tableName)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        return 0;
    }
    return it->second.getColumnCount();
}
bool Database::primaryKeyExists(const string &tableName, const string &id)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        return false;
    }
    return it->second.primaryKeyExists(id);
}
void Database::countSQL(const string &tableName)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Table not found\n";
        return;
    }
    cout << "COUNT = " << it->second.countRows() << endl;
}
void Database::maxSQL(const string &tablename, const string &column)
{
    auto it = tables.find(tablename);
    if (it == tables.end())
    {
        cout << "Table not found\n";
        return;
    }
    cout << "MAX(" << column << ") = " << it->second.maxValue(column) << endl;
}
void Database::minSQL(const string &tableName, const string &column)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Tables not found\n";
        return;
    }
    cout << "MIN(" << column << ") = " << it->second.minValue(column) << endl;
}
void Database::avgSQL(const string &tableName, const string &column)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << "Tables not found\n";
        return;
    }
    cout << "Avg(" << column << ") = " << it->second.avgValue(column) << endl;
}
void Database::saveMetadata()
{
    ofstream file("data/tables.db");
    if (!file)
    {
        cout << "Unable to create metadata file\n";
        return;
    }
    for (const auto &table : tables)
    {
        file << table.first << endl;
    }
    file.close();
}
void Database::loadMetadata()
{
    vector<string> tableNames = storage.loadMetadata();
    for (const auto &tableName : tableNames)
    {
        vector<string> columns;
        vector<vector<string>> rows;
        if (storage.loadTable(tableName, columns, rows))
        {
            Table table;
            table.setColumns(columns);
            for (const auto &rowValues : rows)
            {
                table.insert(rowValues);
            }
            tables[tableName] = table;
        }
    }
}
Database::Database()
{
    loadMetadata();
}

//Drop Table
bool Database::dropTable(const string& tableName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table '"<<tableName<<"' does not exist.\n";
        return false;
    }
    string filePath="data/"+tableName+".db";
    if(remove(filePath.c_str())==0)
    {
        cout<<"Table Deleted Successfully.\n";
    }
    else
    {
        cout<<"Warning: Table Could not be deleted.";
    }
    tables.erase(it);
    cout<<"Table '"<<tableName<<"' dropped successfully.\n";
    return true;
}

//Truncate Table
bool Database::truncateTable(const string& tableName)
{
    auto it = tables.find(tableName);
    if(it == tables.end())
    {
        cout<<"Table '"<<tableName<<"' does not exist.\n";
        return false;
    }
    it->second.truncate();
    cout<<"Table '"<<tableName<<"' truncated successfully.\n";
    return true;
}

//Add column
bool Database::addColumn(const string& tableName, const string& columnName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table '"<<tableName<<"' does not exist.\n";
        return false;
    }
    if(!it->second.addColumn(columnName))
    {
        cout<<"Column '"<<columnName<<"' already exist.\n";
        return false;
    }
     storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
    cout<<"Column '"<<columnName<<"' added successfully.\n";
    return true;
}

//Drop Column
bool Database::dropColumn(const string& tableName, const string& columnName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table '"<<tableName<<"' does not exist.\n";
        return false;
    }
    if(!it->second.dropColumn(columnName))
    {
        cout<<"Column '"<<columnName<<"' does not exist.\n";
        return false;
    }
    storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
    cout<<"Column '"<<columnName<<"' dropped successfully.\n";
    return true;
}

//Describe Table
bool Database::describeTable(const string& tableName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table '"<<tableName<<"' does not exist.\n";
        return false;
    }
    it->second.describe();
    return true;
}