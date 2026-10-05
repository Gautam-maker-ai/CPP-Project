#include "..\include\Table.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <Algorithm>
using namespace std;

//INSERT
void Table::insert(const vector<string> &values)
{
    Row newRow(values);
    rows.push_back(newRow);
}

//DISPLAY
void Table::display()
{
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "-----------";
    }
    cout << endl;
    for (const Row &row : rows)
    {
        for (const string &value : row.values)
        {
            cout << value << "\t";
        }
        cout << endl;
    }
}
void Table::displayColumns(const std::vector<std::string> &selectedColumns)
{
    std::vector<int> indexes;
    for (const std::string &selectedColumn : selectedColumns)
    {
        int index = -1;
        for (size_t i = 0; i, columns.size(); i++)
        {
            if (columns[i] == selectedColumn)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
        {
            cout << "Column does not exist: " << selectedColumn << endl;
            return;
        }
        indexes.push_back(index);
    }
    for (int index : indexes)
    {
        cout << columns[index] << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < indexes.size(); i++)
    {
        cout << "-------------";
    }
    cout << endl;
    for (const Row &row : rows)
    {
        for (int index : indexes)
        {
            cout << row.values[index] << "\t";
        }
        cout << endl;
    }
}
void Table::displayColumn()
{
    std::cout << "Columns:\n";

    for (const auto &column : columns)
    {
        std::cout << column << "\n";
    }
}

//DELETE
void Table::deleteRow(const string &column, const string &op, const string &value)
{
    int columnIndex = -1;
    for (int i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column)
        {
            columnIndex = i;
            break;
        }
    }
    if (columnIndex == -1)
    {
        cout << "Column not found\n";
        return;
    }
    bool found = false;
    for (auto it = rows.begin(); it != rows.end();)
    {
        string currentValue = it->values[columnIndex];
        bool match = false;
        if (op == "=")
        {
            match = (currentValue == value);
        }
        else if (op == "!=")
        {
            match = (currentValue != value);
        }
        else if (op == ">")
        {
            match = (currentValue > value);
        }
        else if (op == "<")
        {
            match = (currentValue < value);
        }
        else if (op == ">=")
        {
            match = (currentValue >= value);
        }
        else if (op == "<=")
        {
            match = (currentValue <= value);
        }
        else
        {
            cout << "Invalid operator: " << op << "\n";
            return;
        }
        if (match)
        {
            it = rows.erase(it);
            found = true;
        }
        else
        {
            ++it;
        }
    }
    if (found)
    {
        cout << "Record(s) deleted Successfully!\n";
    }
    else
    {
        cout << "Record not found\n";
    }
}
void Table::deleteWhereMultiple(const string &column1, const string &op1, const string &value1, const string &logic, const string &column2, const string &op2, const string &value2)
{
    int columnIndex1 = -1;
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column1)
        {
            columnIndex1 = i;
            break;
        }
    }
    if (columnIndex1 == -1)
    {
        cout << "Column 1 Not Found\n";
        return;
    }
    int columnIndex2 = -1;
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column2)
        {
            columnIndex2 = i;
            break;
        }
    }
    if (columnIndex2 == -1)
    {
        cout << "Column 2 not found\n";
        return;
    }
    bool found = false;
    for (auto it = rows.begin(); it != rows.end();)
    {
        string currentValue1 = it->values[columnIndex1];
        string currentValue2 = it->values[columnIndex2];
        bool match1 = false;
        bool match2 = false;
        if (op1 == "=")
        {
            match1 = (currentValue1 == value1);
        }
        else if (op1 == "!=")
        {
            match1 = (currentValue1 != value1);
        }
        else if (op1 == ">")
        {
            match1 = (currentValue1 > value1);
        }
        else if (op1 == "<")
        {
            match1 = (currentValue1 < value1);
        }
        else if (op1 == ">=")
        {
            match1 = (currentValue1 >= value1);
        }
        else if (op1 == "<=")
        {
            match1 = (currentValue1 <= value1);
        }
        else
        {
            cout << "Invalid operator: " << op1 << "\n";
            return;
        }

        // Second condition
        if (op2 == "=")
        {
            match2 = (currentValue2 == value2);
        }
        else if (op2 == "!=")
        {
            match2 = (currentValue2 != value2);
        }
        else if (op2 == ">")
        {
            match2 = (currentValue2 > value2);
        }
        else if (op2 == "<")
        {
            match2 = (currentValue2 < value2);
        }
        else if (op2 == ">=")
        {
            match2 = (currentValue2 >= value2);
        }
        else if (op2 == "<=")
        {
            match2 = (currentValue2 <= value2);
        }
        else
        {
            cout << "Invalid operator: " << op2 << "\n";
            return;
        }

        // AND/OR
        bool finalMatch = false;

        if (logic == "AND")
        {
            finalMatch = match1 && match2;
        }
        else if (logic == "OR")
        {
            finalMatch = match1 || match2;
        }
        else
        {
            cout << "Invalid logic operator: " << logic << "\n";
            return;
        }

        if (finalMatch)
        {
            it = rows.erase(it);
            found = true;
        }
        else
        {
            ++it;
        }
    }

    if (found)
    {
        cout << "Record(s) deleted Successfully!\n";
    }
    else
    {
        cout << "No matching Record found\n";
    }
}

//UPDATE
void Table::updateRow(const string &column,const string &newValue,const string &whereColumn,const string &op,const string &whereValue)
{
    int updateColumnIndex = -1;
    int whereColumnIndex = -1;

    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column)
            {
                updateColumnIndex = i;
                break;
            }
    }
    if (updateColumnIndex == -1)
    {
        cout << "Update Column not found\n";
        return;
    }

    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == whereColumn)
        {
            whereColumnIndex = i;
            break;
        }
    }
    if (whereColumnIndex == -1)
    {
        cout << "Where Column not found\n";
        return;
    }
    bool found = false;

    for (auto &row : rows)
    {
        string currentValue = row.values[whereColumnIndex];

        bool match = false;

        if (op == "=")
        {
            match = (currentValue == whereValue);
        }
        else if (op == "!=")
        {
            match = (currentValue != whereValue);
        }
        else if (op == ">")
        {
            match = (currentValue > whereValue);
        }
        else if (op == "<")
        {
            match = (currentValue < whereValue);
        }
        else if (op == ">=")
        {
            match = (currentValue >= whereValue);
        }
        else if (op == "<=")
        {
            match = (currentValue <= whereValue);
        }
        else
        {
            cout << "Invalid operator: " << op << "\n";
            return;
        }

        if (match)
        {
            row.values[updateColumnIndex] = newValue;
            found = true;
        }
    }

    if (found)
    {
        cout << "Record(s) Updated Successfully!\n";
    }
    else
    {
        cout << "No matching Record found\n";
    }
}

//SAVE
void Table::saveToFile(const string &tableName)
{
    ofstream file("data/" + tableName + ".db");
    if (!file)
    {
        cout << "\nError opening File.";
        return;
    }
    for (size_t i = 0; i < columns.size(); i++)
    {
        file << columns[i];
        if (i != columns.size() - 1)
        {
            file << ",";
        }
    }
    file << "\n";
    for (const auto &row : rows)
    {
        for (int i = 0; i < row.values.size(); i++)
        {
            file << row.values[i];
            if (i != row.values.size() - 1)
            {
                file << ",";
            }
        }
        file << "\n";
    }
    file.close();
}

//LOAD
void Table::loadFromFile(const string &tableName)
{
    ifstream file("data/" + tableName + ".db");
    if (!file)
    {
        return;
    }
    rows.clear();
    columns.clear();
    string line;
    if (getline(file, line))
    {
        stringstream ss(line);
        string col;

        while (getline(ss, col, ','))
        {
            columns.push_back(col);
        }
    }
    while (getline(file, line))
    {
        Row row;
        stringstream ss(line);
        string value;
        while (getline(ss, value, ','))
        {
            row.values.push_back(value);
        }
        rows.push_back(row);
    }
    file.close();
}
//SET COLUMN NAMES
void Table::setColumns(const std::vector<std::string> &cols)
{
    columns = cols;
}
//GET COLUMN NAMES
std::vector<std::string> Table::getColumns() const
{
    return columns;
}

//DISPLAY
void Table::displayWhere(const string &columnName, const string &op, const string &value)
{
    int columnIndex = -1;

    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }
    if (columnIndex == -1)
    {
        cout << "Column Not Found\n";
        return;
    }
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "--------";
    }
    cout << endl;
    bool found = false;
    for (const auto &row : rows)
    {
        string currentValue = row.values[columnIndex];
        bool match = false;

        if (op == "=")
        {
            match = (currentValue == value);
        }
        else if (op == "!=")
        {
            match = (currentValue != value);
        }
        else if (op == ">")
        {
            match = (currentValue > value);
        }
        else if (op == "<")
        {
            match = (currentValue < value);
        }
        else if (op == ">=")
        {
            match = (currentValue >= value);
        }
        else if (op == "<=")
        {
            match = (currentValue <= value);
        }
        else
        {
            cout << "Invalid operator: " << op << endl;
            return;
        }
        if (match)
        {
            for (const auto &cell : row.values)
            {
                cout << cell << "\t";
            }

            cout << endl;
            found = true;
        }
    }
    if (!found)
    {
        cout << "No matching Record found\n";
    }
}
void Table::displayWhereMultiple(const string &column1, const string &op1, const string &value1, const string &logic, const string &column2, const string &op2, const string &value2)
{
    int index1 = -1;
    int index2 = -1;
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column1)
        {
            index1 = i;
        }
        if (columns[i] == column2)
        {
            index2 = i;
        }
    }
    if (index1 == -1 || index2 == -1)
    {
        cout << "Columns Not Found\n";
        return;
    }
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "-----------";
    }
    cout << endl;
    bool found = false;
    for (const auto &row : rows)
    {
        string current1 = row.values[index1];
        string current2 = row.values[index2];

        bool match1 = false;
        bool match2 = false;
        if (op1 == "=")
            match1 = (current1 == value1);
        else if (op1 == "!=")
            match1 = (current1 != value1);
        else if (op1 == ">")
            match1 = (current1 > value1);
        else if (op1 == "<")
            match1 = (current1 < value1);
        else if (op1 == ">=")
            match1 = (current1 >= value1);
        else if (op1 == "<=")
            match1 = (current1 <= value1);

        if (op2 == "=")
            match2 = (current2 == value2);
        else if (op2 == "!=")
            match2 = (current2 != value2);
        else if (op2 == ">")
            match2 = (current2 > value2);
        else if (op2 == "<")
            match2 = (current2 < value2);
        else if (op2 == ">=")
            match2 = (current2 >= value2);
        else if (op2 == "<=")
            match2 = (current2 <= value2);
        bool finalMatch;

        if (logic == "AND")
        {
            finalMatch = match1 && match2;
        }
        else if (logic == "OR")
        {
            finalMatch = match1 || match2;
        }
        else
        {
            cout << "Invalid logical operator: " << logic << endl;
            return;
        }

        if (finalMatch)
        {
            for (const auto &cell : row.values)
            {
                cout << cell << "\t";
            }
            cout << endl;
            found = true;
        }
    }
    if (!found)
    {
        cout << "No matching Record found\n";
    }
}
void Table::displayLimit(int limit)
{
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "--------";
    }
    cout << endl;
    int count = 0;
    for (const auto &row : rows)
    {
        if (count >= limit)
        {
            break;
        }
        for (const auto &value : row.values)
        {
            cout << value << "\t";
        }
        cout << endl;
        count++;
    }
}
void Table::displayDistinct(const std::string &column)
{
    int columnIndex = -1;

    // Find column index
    for (int i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column)
        {
            columnIndex = i;
            break;
        }
    }

    if (columnIndex == -1)
    {
        cout << "Column not found\n";
        return;
    }

    //Store unique values
    vector<string> uniqueValues;

    for (const auto &row : rows)
    {
        string value = row.values[columnIndex];

        bool alreadyExists = false;

        for (const auto &existing : uniqueValues)
        {
            if (existing == value)
            {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists)
        {
            uniqueValues.push_back(value);
        }
    }

    cout<<column <<"\n";

    for (const auto &value : uniqueValues)
    {
        cout<<value<< "\n";
    }
}
void Table::displayGroupBy(const std::string &column)
{
    int columnIndex = -1;

    //Find column index
    for (int i = 0; i < columns.size(); i++)
    {
        if (columns[i] == column)
        {
            columnIndex = i;
            break;
        }
    }

    if (columnIndex == -1)
    {
        cout << "Column not found\n";
        return;
    }

    //Store groups
    vector<string> groupValues;
    vector<int> groupCount;

    for (const auto &row : rows)
    {
        string value = row.values[columnIndex];

        int index = -1;

        //Check whether group already exists
        for (int i = 0; i < groupValues.size(); i++)
        {
            if (groupValues[i] == value)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            groupValues.push_back(value);
            groupCount.push_back(1);
        }
        else
        {
            groupCount[index]++;
        }
    }

    //Display result
    cout << column << "\tCOUNT\n";

    for (int i = 0; i < groupValues.size(); i++)
    {
        cout << groupValues[i] << "\t"
             << groupCount[i] << "\n";
    }
}

//GET ROWS
int Table::getRowCount() const
{
    return rows.size();
}

//SEARCH
void Table::search(const string &keyword)
{
    bool found = false;
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "---------";
    }
    cout << endl;
    for (const auto &row : rows)
    {
        for (const auto &cell : row.values)
        {
            if (cell == keyword)
            {
                for (const auto &value : row.values)
                {
                    cout << value << "\t";
                }
                cout << endl;
                found = true;
                break;
            }
        }
    }
    if (!found)
    {
        cout << "No matching record found.\n";
    }
}

//ORDERBY
void Table::orderBy(const string &columnName, const string &order)
{
    int columnIndex = -1;
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }
    if (columnIndex == -1)
    {
        cout << "Column not found\n";
        return;
    }
    if (order != "ASC" && order != "DESC")
    {
        cout << "Invalid ORDER BY direction\n";
        return;
    }
    if (order == "ASC")
    {
        sort(rows.begin(), rows.end(),
             [columnIndex](const Row &a, const Row &b)
             {
                 return a.values[columnIndex] < b.values[columnIndex];
             });
    }
    else
    {
        sort(rows.begin(), rows.end(),
             [columnIndex](const Row &a, const Row &b)
             {
                 return a.values[columnIndex] > b.values[columnIndex];
             });
    }
    for (const auto &col : columns)
    {
        cout << col << "\t";
    }
    cout << endl;
    for (size_t i = 0; i < columns.size(); i++)
    {
        cout << "---------";
    }
    cout << endl;
    for (const auto &row : rows)
    {
        for (const auto &value : row.values)
        {
            cout << value << "\t";
        }
        cout << endl;
    }
}

//ADVANCED
size_t Table::getColumnCount() const
{
    cout << "DEBUG Column Count = " << columns.size() << endl;
    return columns.size();
}
bool Table::primaryKeyExists(const string &id) const
{
    for (const auto &row : rows)
    {
        if (!row.values.empty() && row.values[0] == id)
        {
            return true;
        }
    }
    return false;
}
int Table::countRows() const
{
    return rows.size();
}
string Table::maxValue(const string &columnName)
{
    int columnIndex = -1;
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }
    if (columnIndex == -1)
    {
        cout << "Column not found";
        return "";
    }
    int mx = stoi(rows[0].values[columnIndex]);
    for (const auto &row : rows)
    {
        mx = max(mx, stoi(row.values[columnIndex]));
    }
    return to_string(mx);
}
string Table::minValue(const string &columnName)
{
    int columnIndex = -1;

    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }

    if (columnIndex == -1)
    {
        cout << "Column not found";
        return "";
    }

    int mn = stoi(rows[0].values[columnIndex]);

    for (const auto &row : rows)
    {
        mn = min(mn, stoi(row.values[columnIndex]));
    }

    return to_string(mn);
}
double Table::avgValue(const string &columnName)
{
    int columnIndex = -1;

    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i] == columnName)
        {
            columnIndex = i;
            break;
        }
    }

    if (columnIndex == -1)
    {
        cout << "Column not found";
        return 0;
    }

    double sum = 0;
    for (const auto &row : rows)
    {
        sum += stoi(row.values[columnIndex]);
    }

    return sum / rows.size();
}
std::vector<Row> Table::getRows() const
{
    return rows;
}

//SELECT
void Table::selectAdvanced(const vector<string> &selectedColumns, const string &whereColumn, const string &op, const string &whereValue, const string &orderColumn, const string &order, int limit)
{
    vector<Row> resultRows = rows;

    // 1. WHERE
    if (!whereColumn.empty())
    {
        int whereIndex = -1;

        for (size_t i = 0; i < columns.size(); i++)
        {
            if (columns[i] == whereColumn)
            {
                whereIndex = i;
                break;
            }
        }

        if (whereIndex == -1)
        {
            cout << "WHERE Column Not Found\n";
            return;
        }

        vector<Row> filteredRows;

        for (const auto &row : resultRows)
        {
            string currentValue = row.values[whereIndex];

            bool match = false;

            if (op == "=")
                match = (currentValue == whereValue);

            else if (op == "!=")
                match = (currentValue != whereValue);

            else if (op == ">")
                match = (currentValue > whereValue);

            else if (op == "<")
                match = (currentValue < whereValue);

            else if (op == ">=")
                match = (currentValue >= whereValue);

            else if (op == "<=")
                match = (currentValue <= whereValue);

            else
            {
                cout << "Invalid operator: " << op << "\n";
                return;
            }

            if (match)
            {
                filteredRows.push_back(row);
            }
        }

        resultRows = filteredRows;
    }

    // 2. ORDER BY
    if (!orderColumn.empty())
    {
        int orderIndex = -1;

        for (size_t i = 0; i < columns.size(); i++)
        {
            if (columns[i] == orderColumn)
            {
                orderIndex = i;
                break;
            }
        }

        if (orderIndex == -1)
        {
            cout << "ORDER BY Column Not Found\n";
            return;
        }

        if (order != "ASC" && order != "DESC")
        {
            cout << "Invalid ORDER BY direction\n";
            return;
        }

        if (order == "ASC")
        {
            sort(
                resultRows.begin(),
                resultRows.end(),
                [orderIndex](const Row &a, const Row &b)
                {
                    return a.values[orderIndex] <
                           b.values[orderIndex];
                });
        }
        else
        {
            sort(
                resultRows.begin(),
                resultRows.end(),
                [orderIndex](const Row &a, const Row &b)
                {
                    return a.values[orderIndex] >
                           b.values[orderIndex];
                });
        }
    }

    // 3. LIMIT
    if (limit > 0 && resultRows.size() > static_cast<size_t>(limit))
    {
        resultRows.resize(limit);
    }

    // 4. Check selected columns
    vector<int> selectedIndexes;

    if (selectedColumns.empty())
    {
        // SELECT *
        for (size_t i = 0; i < columns.size(); i++)
        {
            selectedIndexes.push_back(i);
        }
    }
    else
    {
        for (const string &selectedColumn : selectedColumns)
        {
            int index = -1;

            for (size_t i = 0; i < columns.size(); i++)
            {
                if (columns[i] == selectedColumn)
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
            {
                cout << "Column Not Found: "
                     << selectedColumn << "\n";
                return;
            }

            selectedIndexes.push_back(index);
        }
    }

    // 5. Display Header
    for (int index : selectedIndexes)
    {
        cout << columns[index] << "\t";
    }

    cout << endl;

    for (size_t i = 0; i < selectedIndexes.size(); i++)
    {
        cout << "--------";
    }
    cout << endl;

    // 6. Display Rows
    if (resultRows.empty())
    {
        cout << "No matching Record found\n";
        return;
    }

    for (const auto &row : resultRows)
    {
        for (int index : selectedIndexes)
        {
            cout << row.values[index] << "\t";
        }

        cout << endl;
    }
}
//Truncate Command
void Table::truncate()
{
    rows.clear();
}
//Add Column
bool Table::addColumn(const string& columnName)
{
    for(const string& column : columns)
    {
        if(column==columnName)
        {
            return false;
        }
    }
    columns.push_back(columnName);
    for(Row& row : rows)
    {
        row.values.push_back("");
    }
    return true;
}
//Drop Column
bool Table::dropColumn(const string& columnName)
{
    int columnIndex=-1;
    for(int i=0;i<columns.size();i++)
    {
        if(columns[i]==columnName)
        {
            columnIndex=i;
            break;
        }
    }
    if(columnIndex==-1)
    {
        return false;
    }
    columns.erase(columns.begin() + columnIndex);
    for(Row& row : rows)
    {
        if(columnIndex<row.values.size())
        {
            row.values.erase(row.values.begin()+ columnIndex);
        }
    }
    return true;
}
//Describe Table
void Table::describe() const 
{
    cout<<"\n-------------------------------\n";
    cout<<"      TABLE STRUCTURE    \n";
    cout<<"\n-------------------------------\n";
    cout<<"Columns: "<<columns.size()<<endl;
    cout<<"Rows: "<<rows.size()<<endl;
    cout<<"\nColumn Names:\n";
    for(int i=0;i<columns.size();i++)
    {
        cout<<i+1<<". "<<columns[i]<<endl;
    }
    cout<<"-----------------------------------\n";
}
