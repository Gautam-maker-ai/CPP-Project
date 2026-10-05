#include "..\include\Database.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;
int main()
{
    Database db;
    string command;
    while (true)
    {
        cout << "MiniDB >";
        getline(cin, command);
        if (command == "EXIT")
        {
            cout << "Goodbye!!\n";
            break;
        }
        stringstream ss(command);
        vector<string> tokens;
        string token;
        for (char ch : command)
        {
            if (ch == ' ' || ch == ',')
            {
                if (!token.empty())
                {
                    tokens.push_back(token);
                    token.clear();
                }
            }
            else
            {
                token += ch;
            }
        }
        if (!token.empty())
        {
            tokens.push_back(token);
        }
        if (tokens.empty())
        {
            continue;
        }
        // cout << "Tokens:\n";
        // for (size_t i = 0; i < tokens.size(); i++)
        // {
        //     cout << i << " = [" << tokens[i] << "]" << endl;
        // }
        cout << endl;
        // Drop Table
        if (tokens.size() == 3 && tokens[0] == "DROP" && tokens[1] == "TABLE")
        {
            db.dropTable(tokens[2]);
            continue;
        }
        // Truncate Table
        if (tokens.size() == 3 && tokens[0] == "TRUNCATE" && tokens[1] == "TABLE")
        {
            db.truncateTable(tokens[2]);
            continue;
        }
        // Describe Table
        if (tokens.size() == 2 && tokens[0] == "DESCRIBE")
        {
            db.describeTable(tokens[1]);
            continue;
        }
        // Alter Add column
        if (tokens.size() == 6 && tokens[0] == "ALTER" && tokens[1] == "TABLE" && tokens[3] == "ADD" && tokens[4] == "COLUMN")
        {
            db.addColumn(tokens[2], tokens[5]);
            continue;
        }
        // Alter Drop Column
        if (tokens.size() == 6 && tokens[0] == "ALTER" && tokens[1] == "TABLE" && tokens[3] == "DROP" && tokens[4] == "COLUMN")
        {
            db.dropColumn(tokens[2], tokens[5]);
            continue;
        }
        // Create Parser
        if (tokens[0] == "CREATE")
        {
            if (tokens.size() >= 4 && tokens[1] == "TABLE")
            {
                vector<string> cols;
                for (size_t i = 3; i < tokens.size(); i++)
                {
                    string col = tokens[i];
                    if (!col.empty() && col.front() == '(')
                    {
                        col.erase(0, 1);
                    }
                    if (!col.empty() && col.back() == ')')
                    {
                        col.pop_back();
                    }
                    if (!col.empty() && col.back() == ',')
                    {
                        col.pop_back();
                    }
                    if (!col.empty())
                    {
                        cols.push_back(col);
                    }
                }
                db.createTable(tokens[2], cols);
            }
            else
            {
                cout << "Invalid CREATE command\n";
            }
        }

        // Insert Parser
        else if (tokens[0] == "INSERT")
        {
            if (tokens.size() >= 5 && tokens[1] == "INTO" && tokens[3] == "VALUES")
            {
                vector<string> values;
                for (size_t i = 4; i < tokens.size(); i++)
                {
                    string value = tokens[i];
                    if (!value.empty() && value.front() == '(')
                    {
                        value.erase(0, 1);
                    }
                    if (!value.empty() && value.back() == ')')
                    {
                        value.pop_back();
                    }
                    if (!value.empty() && value.back() == ',')
                    {
                        value.pop_back();
                    }
                    if (!value.empty())
                    {
                        values.push_back(value);
                    }
                }
                size_t expected = db.getColumnCount(tokens[2]);
                if (expected == 0)
                {
                    cout << "Table Not Found\n";
                    continue;
                }
                db.insert(tokens[2], values);
                cout << "Record inserted Successfully\n";
            }
            else
            {
                cout << "Invalid INSERT command\n";
            }
        }

        // SELECT
        else if (tokens[0] == "SELECT")
        {
            for (size_t i = 0; i < tokens.size(); i++)
            {
                cout << i << " : " << tokens[i] << endl;
            }
            if (tokens.size() == 4 && tokens[1] == "COUNT(*)" && tokens[2] == "FROM")
            {
                db.countSQL(tokens[3]);
            }

            // SELECT MAX(column) FROM table
            else if (tokens.size() == 4 && tokens[2] == "FROM" && tokens[1].find("MAX(") == 0)
            {
                string col = tokens[1].substr(4);
                col.pop_back();
                db.maxSQL(tokens[3], col);
            }
            // SELECT MIN(column) FROM table
            else if (tokens.size() == 4 && tokens[2] == "FROM" && tokens[1].find("MIN(") == 0)
            {
                string col = tokens[1].substr(4);
                col.pop_back();
                db.minSQL(tokens[3], col);
            }
            // SELECT AVG(column) FROM table
            else if (tokens.size() == 4 && tokens[2] == "FROM" && tokens[1].find("AVG(") == 0)
            {
                string col = tokens[1].substr(4);
                col.pop_back();
                db.avgSQL(tokens[3], col);
            }
            // SELECT * FROM table
            else if (tokens.size() == 4 && tokens[1] == "*" && tokens[2] == "FROM")
            {
                db.select(tokens[3]);
            }
            // SELECT * FROM table WHERE column = value
            else if (tokens.size() == 8 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "WHERE" && (tokens[6] == "=" || tokens[6] == "!=" || tokens[6] == ">" || tokens[6] == "<" || tokens[6] == ">=" || tokens[6] == "<="))
            {
                db.selectWhere(tokens[3], tokens[5], tokens[6], tokens[7]);
            }
            else if (tokens.size() == 12 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "WHERE" && (tokens[6] == "=" || tokens[6] == "!=" || tokens[6] == ">" || tokens[6] == "<" || tokens[6] == ">=" || tokens[6] == "<=") && (tokens[8] == "AND" || tokens[8] == "OR"))
            {
                db.selectWhereMultiple(tokens[3], tokens[5], tokens[6], tokens[7], tokens[8], tokens[9], tokens[10], tokens[11]);
            }
            // SELECT * FROM table ORDER BY column
            else if (tokens.size() == 8 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "ORDER" && tokens[5] == "BY" && (tokens[7] == "ASC" || tokens[7] == "DESC"))
            {
                db.orderBy(tokens[3], tokens[6], tokens[7]);
            }
            // SELECT * FROM table LIMIT number
            else if (tokens.size() == 6 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "LIMIT")
            {
                db.selectLimit(tokens[3], stoi(tokens[5]));
            }
            else if (tokens.size() == 5 && tokens[0] == "SELECT" && tokens[1] == "DISTINCT" && tokens[3] == "FROM")
            {
                db.selectDistinct(tokens[4], tokens[2]);
            }
            else if (tokens.size() == 6 && tokens[0] == "SELECT" && tokens[2] == "FROM" && tokens[4] == "GROUP" && tokens[5] == "BY")
            {
                db.selectGroupBy(tokens[3], tokens[1]);
            }
            //  SELECT * WHERE + ORDER BY + LIMIT
            else if (tokens.size() == 14 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "WHERE" && tokens[8] == "ORDER" && tokens[9] == "BY" && tokens[12] == "LIMIT" && (tokens[6] == "=" || tokens[6] == "!=" || tokens[6] == ">" || tokens[6] == "<" || tokens[6] == ">=" || tokens[6] == "<=") && (tokens[11] == "ASC" || tokens[11] == "DESC"))
            {
                vector<string> selectedColumns;
                db.selectAdvanced(tokens[3], selectedColumns, tokens[5], tokens[6], tokens[7], tokens[10], tokens[11], stoi(tokens[13]));
            }

            // SELECT specific columns WHERE + ORDER BY + LIMIT
            else if (tokens.size() == 15 && tokens[3] == "FROM" && tokens[5] == "WHERE" && tokens[9] == "ORDER" && tokens[10] == "BY" && tokens[13] == "LIMIT" && (tokens[12] == "ASC" || tokens[12] == "DESC") && (tokens[7] == "=" || tokens[7] == "!=" || tokens[7] == ">" || tokens[7] == "<" || tokens[7] == ">=" || tokens[7] == "<="))
            {
                vector<string> selectedColumns;
                selectedColumns.push_back(tokens[1]);
                selectedColumns.push_back(tokens[2]);

                db.selectAdvanced(tokens[4], selectedColumns, tokens[6], tokens[7], tokens[8], tokens[11], tokens[12], stoi(tokens[14]));
            }

            // SELECT * WHERE + ORDER BY
            else if (tokens.size() == 12 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "WHERE" && tokens[8] == "ORDER" && tokens[9] == "BY" && (tokens[6] == "=" || tokens[6] == "!=" || tokens[6] == ">" || tokens[6] == "<" || tokens[6] == ">=" || tokens[6] == "<=") && (tokens[11] == "ASC" || tokens[11] == "DESC"))
            {
                vector<string> selectedColumns;

                db.selectAdvanced(tokens[3], selectedColumns, tokens[5], tokens[6], tokens[7], tokens[10], tokens[11], -1);
            }

            // SELECT specific columns WHERE + ORDER BY
            else if ( tokens.size() == 13 && tokens[3] == "FROM" && tokens[5] == "WHERE" && tokens[9] == "ORDER" && tokens[10] == "BY" && (tokens[12] == "ASC" || tokens[12] == "DESC") && (tokens[7] == "=" || tokens[7] == "!=" || tokens[7] == ">" || tokens[7] == "<" || tokens[7] == ">=" || tokens[7] == "<="))
            {
                vector<string> selectedColumns;
                selectedColumns.push_back(tokens[1]);
                selectedColumns.push_back(tokens[2]);
                db.selectAdvanced(tokens[4], selectedColumns, tokens[6], tokens[7], tokens[8], tokens[1], tokens[12], -1);
            }

            // SELECT * WHERE + LIMIT
            else if (tokens.size() == 10 && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "WHERE" && tokens[8] == "LIMIT" && (tokens[6] == "=" || tokens[6] == "!=" || tokens[6] == ">" || tokens[6] == "<" || tokens[6] == ">=" || tokens[6] == "<="))
            {
                vector<string> selectedColumns;

                db.selectAdvanced(tokens[3], selectedColumns, tokens[5], tokens[6], tokens[7], "", "", stoi(tokens[9]));
            }

            // SELECT specific columns WHERE + LIMIT
            else if (tokens.size() == 11 && tokens[3] == "FROM" && tokens[5] == "WHERE" && tokens[9] == "LIMIT" && (tokens[7] == "=" || tokens[7] == "!=" || tokens[7] == ">" || tokens[7] == "<" || tokens[7] == ">=" || tokens[7] == "<="))
            {
                vector<string> selectedColumns;
                selectedColumns.push_back(tokens[1]);
                selectedColumns.push_back(tokens[2]);
                db.selectAdvanced(tokens[4], selectedColumns, tokens[6], tokens[7], tokens[8], "", "", stoi(tokens[10]));
            }
            else if (tokens.size() == 9 && tokens[0] == "SELECT" && tokens[1] == "*" && tokens[2] == "FROM" && tokens[4] == "ORDER" && tokens[5] == "BY" && (tokens[7] == "ASC" || tokens[7] == "DESC") && tokens[8] == "LIMIT")
            {
                vector<string> selectedColumns;

                db.selectAdvanced(tokens[3], selectedColumns, "", "", "", tokens[6], tokens[7], stoi(tokens[8]));
            }
            else
            {
                int fromIndex = -1;
                // Find FROM
                for (size_t i = 1; i < tokens.size(); i++)
                {
                    if (tokens[i] == "FROM")
                    {
                        fromIndex = i;
                        break;
                    }
                }
                if (fromIndex != -1 &&
                    fromIndex > 1 &&
                    fromIndex + 1 < tokens.size())
                {
                    vector<string> selectedColumns;

                    // Collect columns before FROM
                    for (int i = 1; i < fromIndex; i++)
                    {
                        string column = tokens[i];

                        // Remove comma from end
                        if (!column.empty() && column.back() == ',')
                        {
                            column.pop_back();
                        }

                        if (!column.empty())
                        {
                            selectedColumns.push_back(column);
                        }
                    }

                    db.selectColumns(tokens[fromIndex + 1], selectedColumns);
                }
                else
                {
                    cout << "Invalid SELECT Command\n";
                }
            }
        }
        // SHOW
        else if (tokens[0] == "SHOW")
        {
            if (tokens.size() == 2 && tokens[1] == "TABLES")
            {
                db.showTables();
            }
            else if (tokens.size() == 4 && tokens[0] == "SHOW" && tokens[1] == "COLUMNS" && tokens[2] == "FROM")
            {
                db.showColumn(tokens[3]);
            }
            else
            {
                cout << "Invalid SHOW command\n";
            }
        }

        // DELETE
        else if (tokens[0] == "DELETE")
        {
            if (tokens.size() == 11 && tokens[1] == "FROM" && tokens[3] == "WHERE" && (tokens[5] == "=" || tokens[5] == "!=" || tokens[5] == "<=" || tokens[5] == ">=" || tokens[5] == "<" || tokens[5] == ">") && (tokens[7] == "AND" || tokens[7] == "OR") && (tokens[9] == "=" || tokens[9] == "!=" || tokens[9] == ">" || tokens[9] == "<" || tokens[9] == ">=" || tokens[9] == "<="))
            {
                cout << "Multiple DELETE Condition detected\n";
                db.deleteWhereMultiple(tokens[2], tokens[4], tokens[5], tokens[6], tokens[7], tokens[8], tokens[9], tokens[10]);
            }

            // DELETE with single condition
            else if (tokens.size() == 7 && tokens[1] == "FROM" && tokens[3] == "WHERE" && (tokens[5] == "=" || tokens[5] == "!=" || tokens[5] == ">" || tokens[5] == "<" || tokens[5] == ">=" || tokens[5] == "<="))
            {
                db.deleteRecord(tokens[2], tokens[4], tokens[5], tokens[6]);
            }
            else
            {
                cout << "Invalid Delete Command\n";
            }
        }

        // UPDATE
        else if (tokens[0] == "UPDATE")
        {
            for (size_t i = 0; i < tokens.size(); i++)
    {
        cout << i << " : " << tokens[i] << endl;
    }
            if (tokens.size() == 10 && tokens[2] == "SET" && tokens[4] == "=" && tokens[6] == "WHERE" && (tokens[8] == "=" || tokens[8] == "!=" || tokens[8] == ">" || tokens[8] == "<" || tokens[8] == ">=" || tokens[8] == "<="))
            {
                db.updateRecord(tokens[1], tokens[3], tokens[5], tokens[7], tokens[8], tokens[9]);
            }
            else
            {
                cout << "Invalid UPDATE command\n";
            }
        }

        // LOAD
        else if (tokens[0] == "LOAD")
        {
            if (tokens.size() == 2)
            {
                db.loadTable(tokens[1]);
            }
            else
            {
                cout << "Invalid LOAD Command\n";
            }
        }

        // COUNT
        else if (tokens[0] == "COUNT")
        {
            if (tokens.size() == 2)
            {
                db.countRecords(tokens[1]);
            }
            else
            {
                cout << "Invalid COUNT Command\n";
            }
        }

        // SEARCH
        else if (tokens[0] == "SEARCH")
        {
            if (tokens.size() == 3)
            {
                db.searchRecord(tokens[1], tokens[2]);
            }
            else
            {
                cout << "Invalid SEARCH command\n";
            }
        }

        // ORDERBY
        else if (tokens.size() == 4 && tokens[0] == "ORDERBY")
        {
            db.orderBy(tokens[1], tokens[2], tokens[3]);
        }

        // LIMIT
        else if (tokens.size() == 3 && tokens[0] == "LIMIT")
        {
            db.selectLimit(tokens[1], stoi(tokens[2]));
        }
    }
    return 0;
}
