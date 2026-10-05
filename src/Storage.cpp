#include "..\include\Storage.h"
#include<fstream>
#include<sstream>
#include<iostream>
using namespace std;
void Storage::saveTable(const string &tableName, const vector<string> &columns, const vector<Row> &rows)
{
    ofstream file("data/" + tableName + ".db");
    if(!file)
    {
        cout<<"Unable to save table: "<<tableName<<endl;
        return ;
    }
    for(size_t i=0;i<columns.size();i++)
    {
        file<<columns[i];
        if(i<columns.size()-1)
        {
            file<<",";
        }
    }
    file<<endl;
    for(const auto &row : rows)
    {
        for(size_t i=0;i<row.values.size();i++)
        {
            file<<row.values[i];
            if(i<row.values.size()-1)
            {
                file<<",";
            }
        }
        file<<endl;
    }
    file.close();
}
bool Storage::loadTable(const string &tableName, vector<string> &columns, vector<vector<string>> &rows)
{
    ifstream file("data/" + tableName + ".db");
    if(!file)
    {
        return false;
    }
    columns.clear();
    rows.clear();
    string line;
    if(getline(file,line))
    {
        stringstream ss(line);
        string column;
        while(getline(ss,column, ','))
        {
            columns.push_back(column);
        }
    }
    while(getline(file,line))
    {
        if(line.empty())
        {
            continue;
        }
        vector<string> row;
        stringstream ss(line);
        string value;
        while(getline(ss,value,','))
        {
            row.push_back(value);
        }
        rows.push_back(row);
    }
    file.close();
    if(columns.empty())
    {
        return false;
    }
    return true;
}
void Storage::saveMetadata(const vector<string> &tableNames)
{
    ofstream file("data/tables.db");
    if(!file)
    {
        cout<<"Unable to save metadata\n";
        return ;
    }
    for(const auto &tableName : tableNames)
    {
        file<<tableName<<endl;
    }
    file.close();
}
vector<string> Storage::loadMetadata()
{
    vector<string> tableNames;
    ifstream file("data/tables.db");
    if(!file)
    {
        return tableNames;
    }
     
    string tableName;
    while(getline(file, tableName))
    {
        if(!tableName.empty())
        {
            tableNames.push_back(tableName);
        }
    }
    file.close();
    return tableNames;
}