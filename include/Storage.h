#ifndef STORAGE_H
#define STORAGE_H
#include<string>
#include<vector>
#include "Row.h"
class Storage
{
    public: 
           void saveTable(const std::string &tableName, const std::vector<std::string> &columns, const std::vector<Row> &rows);//std::vector<std::vector<std::string>> meaning of this is string ke multiple vectors ka ek vector
           bool loadTable(const std::string &tableName,std::vector<std::string> &columns, std::vector<std::vector<std::string>> &rows);
           void saveMetadata(const std::vector<std::string> &tableNames);
           std::vector<std::string> loadMetadata();
};
#endif