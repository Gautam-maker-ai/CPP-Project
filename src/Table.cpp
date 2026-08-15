#include "..\include\Table.h"
#include<iostream>
#include<fstream>
#include<sstream>
#include<Algorithm>
using namespace std;
void Table::insert(const vector<string>& values)
{
    Row newRow(values);
    rows.push_back(newRow);
}
void Table::display()
{
    for(const auto &col : columns)
    {
        cout<<col<<"\t";
    }
    cout<<endl;
    for(size_t i=0;i<columns.size();i++)
    {
        cout<<"-----------";
    }
    cout<<endl;
    for(const Row& row : rows)
    {
        for(const string& value : row.values)
        {
            cout<<value<<"\t";
        }
        cout<<endl;
    }
}
void Table::deleteRow(const string &id)
{
    for(auto it=rows.begin();it!=rows.end();it++)
    {
        if(it->values[0]==id)
        {
            rows.erase(it);
            cout<<"Record Deleted Successfully\n";
            return;
        }
    }
    cout<<"Record Not Found\n";
}
void Table::updateRow(const string& column,
                      const string& newValue,
                      const string& whereColumn,
                      const string& whereValue)
{
    int updateIndex = -1;
    int whereIndex = -1;

    // Column indexes find karo
    for(size_t i = 0; i < columns.size(); i++)
    {
        if(columns[i] == column)
            updateIndex = i;

        if(columns[i] == whereColumn)
            whereIndex = i;
    }

    if(updateIndex == -1 || whereIndex == -1)
    {
        cout << "Column not found\n";
        return;
    }

    bool found = false;

    for(auto &row : rows)
    {
        if(row.values[whereIndex] == whereValue)
        {
            row.values[updateIndex] = newValue;
            found = true;
        }
    }

    if(found)
        cout << "Record Updated Successfully\n";
    else
        cout << "Record Not Found\n";
}
void Table::saveToFile(const string &tableName)
{
    ofstream file("data/"+tableName+".db");
    if(!file)
    {
        cout<<"\nError opening File.";
        return ;    
    }
    for(size_t i=0;i<columns.size();i++)
    {
        file<<columns[i];
        if(i!=columns.size()-1)
        {
            file<<",";  
        }
    }
    file<<"\n";
    for(const auto &row:rows)
    {
        for(int i=0;i<row.values.size();i++)
        {
            file<<row.values[i];
            if(i!=row.values.size()-1)
            {
                file<<",";
            }
        }
        file<<"\n";
    }
    file.close();
}
void Table::loadFromFile(const string &tableName)
{
    ifstream file("data/"+tableName+".db");
    if(!file)
    {
        return ;
    }
    rows.clear();
    columns.clear();
    string line;
    if(getline(file, line))
    {
        stringstream ss(line);
        string col;

        while(getline(ss, col, ','))
        {
            columns.push_back(col);
        }
    }
    while(getline(file,line))
    {
        Row row;
        stringstream ss(line);
        string value;
        while(getline(ss,value,','))
        {
            row.values.push_back(value);
        }
        rows.push_back(row);
    }
    file.close();
}
void Table::setColumns(const std::vector<std::string>& cols)
{
    columns=cols;
}
std::vector<std::string> Table::getColumns() const
{
    return columns;
}
void Table::displayWhere(const string &columnName, const string &value)
{
    int columnIndex=-1;
    for(size_t i=0;i<columns.size();i++)
    {
        if(columns[i]==columnName)
        {
            columnIndex=i;
            break;
        }
    }
    if(columnIndex==-1)
    {
        cout<<"Column Not Found\n";
        return;
    }
    for(const auto &cols : columns)
    {
        cout<<cols<<"\t";
    }
    cout<<endl;
    for(size_t i=0;i<columns.size();i++)
    {
        cout<<"--------";
    }
    cout<<endl;
    bool found=false;
    for(const auto &row : rows)
    {
        if(row.values[columnIndex]==value)
        {
            for(const auto &cell : row.values)
            {
                cout<<cell<<"\t";
            }
            cout<<endl;
            found=true;
            //break;
        }
    }
    if(!found)
    {
        cout<<"No matching Record found\n";
    }
}
int Table::getRowCount() const
{
    return rows.size();  
}
void Table::search(const string &keyword)
{
    bool found = false;
    for(const auto &col : columns)
    {
        cout<<col<<"\t";
    }
    cout<<endl;
    for(size_t i=0;i<columns.size();i++)
    {
        cout<<"---------";
    }
    cout<<endl;
    for(const auto&row : rows)
    {
        for(const auto&cell : row.values)
        {
            if(cell==keyword)
            {
                for(const auto&value : row.values)
                {
                    cout<<value<<"\t";
                }
                cout<<endl;
                found=true;
                break;
            }
        }
    }
    if(!found)
    {
        cout<<"No matching record found.\n";
    }
}
void Table::orderBy(const string &columnName)
{
    int columnIndex = -1;
    for(size_t i=0;i<columns.size();i++)
    {
        if(columns[i]==columnName)
        {
            columnIndex = i;
            break;
        }

    }
    if(columnIndex==-1)
    {
        cout<<"Column not found\n";
        return ;
    }
    sort(rows.begin(),rows.end(),[columnIndex](const Row &a, const Row &b)
    {
        return a.values[columnIndex] < b.values[columnIndex];
    });
    for(const auto &col : columns)
    {
        cout<<col<<"\t";
    }
    cout<<endl;
    for(size_t i=0;i<columns.size();i++)
    {
            cout<<"---------";
    }
    cout<<endl;
    for(const auto &row : rows)
    {
        for(const auto &value : row.values)
        {
            cout<<value<<"\t";
        }
        cout<<endl;
    }
}
void Table::displayLimit(int limit)
{
    for(const auto&col : columns)
    {
        cout<<col<<"\t";
    }
    cout<<endl;
    for(size_t i=0;i<columns.size();i++)
    {
        cout<<"--------";
    }
    cout<<endl;
    int count=0;
    for(const auto&row : rows)
    {
        if(count>=limit)
        {
            break;
        }
        for(const auto&value : row.values)
        {
            cout<<value<<"\t";
        }
        cout<<endl;
        count++;
    }
}
size_t Table::getColumnCount() const
{
    cout<<"DEBUG Column Count = "<<columns.size()<<endl;
    return columns.size();
}
bool Table::primaryKeyExists(const string &id) const
{
    for(const auto &row : rows)
    {
        if(!row.values.empty() && row.values[0]==id)
        {
            return true;
        }
    }
    return false;
}
int Table::countRows() const{
    return rows.size();
}
string Table::maxValue(const string &columnName)
{
    int columnIndex = -1;
    for(size_t i=0;i<columns.size();i++)
    {
        if(columns[i]==columnName)
        {
            columnIndex = i;
            break;
        }
    }
    if(columnIndex==-1)
    {
        cout<<"Column not found";
        return "";
    }
    int mx = stoi(rows[0].values[columnIndex]);
    for(const auto &row:rows)
    {
        mx = max(mx,stoi(row.values[columnIndex]));
    }
    return to_string(mx); 
}
string Table::minValue(const string &columnName)
{
    int columnIndex = -1;

    for(size_t i = 0; i < columns.size(); i++)
    {
        if(columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }

    if(columnIndex == -1)
    {
        cout<<"Column not found";
        return "";
    }

    int mn = stoi(rows[0].values[columnIndex]);

    for(const auto &row : rows)
    {
        mn = min(mn, stoi(row.values[columnIndex]));
    }

    return to_string(mn);
}
double Table::avgValue(const string &columnName)
{
    int columnIndex = -1;

    for(size_t i = 0; i < columns.size(); i++)
    {
        if(columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }

    if(columnIndex == -1)
    {
        cout<<"Column not found";                                   
        return 0;
    }

    double sum=0;
    for(const auto &row : rows)
    {
       sum += stoi(row.values[columnIndex]);
    }

    return sum/rows.size();
}
std::vector<Row> Table::getRows() const
{
    return rows;
}