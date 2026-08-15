#include "..\include\Database.h"
#include<iostream>
#include<fstream>
using namespace std;
void Database::createTable(const string &tableName, const vector<string>& cols)
{
    if(tables.find(tableName)!=tables.end())
    {
        cout<<"Table Already exists!\n";
        return;
    }
    tables[tableName] = Table();
    tables[tableName].setColumns(cols);
    storage.saveTable(tableName,tables[tableName].getColumns(),tables[tableName].getRows());
    saveMetadata();
   cout<< "Table "<<tableName<<" created Successfully:\n";
}

void Database::insert(const string &tableName,const vector<string> &values)
{
    auto it=tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"\nTables does not exist";
        return ;
    }
    it->second.insert(values);
    storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
}
void Database::select(const string &tableName)
{
    auto it=tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"\nTable does not exist";
        return ;
    }
    it->second.display();
}
 
void Database::showTables()
{
    if(tables.empty())
    {
        cout<<" No Tables found\n";
        return ;
    }
    cout<<"Tables In Dashboard\n";
    cout<<"------------------\n";
    for(const auto &table : tables)
    {
        cout<<table.first<<endl;//table.first yha pe unordered map hai like -> unordered_map<string, Table> tables;
    }
}
void Database::deleteRecord(const string &tableName, const string &id)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table Does Not Exist\n";
        return ;
    }
    it->second.deleteRow(id);
    storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
    
}
void Database::updateRecord(const string& tableName, const string& column, const string& newValue, const string& whereColumn, const string& whereValue)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Tables does not exist\n";
        return ;
    }
    it->second.updateRow(column, newValue, whereColumn, whereValue);
    storage.saveTable(tableName,it->second.getColumns(),it->second.getRows());
}
void Database::loadTable(const string &tableName)
{
    auto it=tables.find(tableName);
    if(it==tables.end())
    {
        tables[tableName]=Table();
    }
    tables[tableName].loadFromFile(tableName);
    cout<<"Table "<<tableName<<" loaded successfully.\n";
}
void Database::selectWhere(const string &tableName, const string &columnName, const string &value)
{
    auto it=tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Tables not found:\n";
        return ;
    }
    it->second.displayWhere(columnName,value);
}
void Database::countRecords(const string &tableName)
{
    auto it=tables.find(tableName);

    if(it==tables.end())
    {
        cout<<"Table Not Found\n";
        return;
    }
    cout <<"Total Records : "<<it->second.getRowCount()<<endl;
}
void Database::searchRecord(const string &tableName, const string &keyword)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Tables Does Not Exist\n";
        return ;
    }
    it->second.search(keyword);
}
void Database::orderBy(const string &tableName, const string &columnName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table not found\n";
        return ;
    }
    it->second.orderBy(columnName);
}
void Database::selectLimit(const string &tableName, int limit)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table not found\n";
        return ;
    }
    it->second.displayLimit(limit);
}
size_t Database::getColumnCount(const string &tableName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        return 0;
    }
    return it->second.getColumnCount();
}
bool Database::primaryKeyExists(const string &tableName, const string &id)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        return false;
    }
    return it->second.primaryKeyExists(id);
}
void Database::countSQL(const string &tableName)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Table not found\n";
        return ;
    }
    cout<<"COUNT = "<<it->second.countRows()<<endl;
}
void Database::maxSQL(const string &tablename, const string &column)
{
    auto it = tables.find(tablename);
    if(it==tables.end())
    {
        cout<<"Table not found\n";
        return;
    }
    cout<<"MAX("<<column<<") = "<<it->second.maxValue(column)<<endl;
}
void Database::minSQL(const string &tableName, const string &column)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Tables not found\n";
        return ;
    }
    cout<<"MIN("<<column<<") = "<<it->second.minValue(column)<<endl;
}
void Database::avgSQL(const string &tableName, const string &column)
{
    auto it = tables.find(tableName);
    if(it==tables.end())
    {
        cout<<"Tables not found\n";
        return ;
    }
    cout<<"Avg("<<column<<") = "<<it->second.avgValue(column)<<endl;
}
void Database::saveMetadata()
{
    ofstream file("data/tables.db");
    if(!file)
    {
        cout<<"Unable to create metadata file\n";
        return ;
    }
    for(const auto &table : tables)
    {
        file<<table.first<<endl;
    }
    file.close();
}
void Database::loadMetadata()
{
    vector<string> tableNames = storage.loadMetadata();
    for(const auto &tableName : tableNames)
    {
        vector<string> columns;
        vector<vector<string>> rows;
        if(storage.loadTable(tableName, columns, rows))
        {
            Table table;
            table.setColumns(columns);
            for(const auto & rowValues : rows)
            {
                table.insert(rowValues);
            }
            tables[tableName]=table;
        }
    }
}
Database::Database()
{
    loadMetadata();
}
