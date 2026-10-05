#ifndef ROW_H
#define ROW_H
#include<vector>
#include<string>
class Row
{
    public:
           std::vector<std::string> values;
           Row(){};
           Row(const std::vector<std::string> &data)
           {
            values=data;
           }
};
#endif