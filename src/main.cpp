#include "..\include\Database.h"
#include<iostream>
#include<string>
#include<sstream>
#include<vector>
using namespace std;
int main()
{
    Database db;
    string command;
    while(true)
    {
        cout<<"MiniDB >";
        getline(cin,command);
        if(command=="EXIT")
        {
            cout<<"Goodbye!!\n";
            break;
        }
        stringstream ss(command);
        vector<string> tokens;
        string token;
        cout << "Tokens:\n";
        for(size_t i = 0; i < tokens.size(); i++)
        {
          cout << i << " = [" << tokens[i] << "]" << endl;
        }
        cout<<endl;
        for(char ch : command)
        {
            if(ch==' ' || ch==',' || ch=='(' || ch==')')
            {
                if(!token.empty())
                {
                    tokens.push_back(token);
                    token.clear();
                }
            }
            else
            {
                token+=ch;
            }
        }
        if(!token.empty())
        {
            tokens.push_back(token);
        }
        if(tokens.empty())
        {
            continue;
        }
        if(tokens.empty())
        {
           continue;
        }
        //Create Parser
        if(tokens[0]=="CREATE")//iss line ko Command Dispatching Bolte hai
            {
                if(tokens.size()>=4 && tokens[1]=="TABLE")
                {
                    vector<string> cols;
                    for(size_t i=3; i<tokens.size();i++)
                    {
                        string col = tokens[i];
                        if(!col.empty() && col.front()=='(')
                        {
                            col.erase(0,1);
                        }
                        if(!col.empty() && col.back()==')')
                        {
                            col.pop_back();
                        }
                        if(!col.empty() && col.back()==',')
                        {
                            col.pop_back();
                        }
                        if(!col.empty())
                        {
                            cols.push_back(col);
                        }
                    }
                    db.createTable(tokens[2],cols);
                }
                else
                {
                    cout<<"Invalid CREATE command\n";
                }
            }
        //Insert Parser
        else if(tokens[0]=="INSERT")//iss line ko Command Dispatching Bolte hai 
        {
            if(tokens.size()>=5 && tokens[1]=="INTO" && tokens[3]=="VALUES")
            {
                vector<string> values;
                for(size_t i=4;i<tokens.size();i++)
                {
                    string value = tokens[i];
                    if(!value.empty() && value.front()=='(')
                    {
                        value.erase(0,1);
                    }
                    if(!value.empty() && value.back()==')')
                    {
                        value.pop_back();
                    }
                    if(!value.empty() && value.back()==',')
                    {
                        value.pop_back();
                    }
                    if(!value.empty())
                    {
                        values.push_back(value);
                    }
                }
                size_t expected = db.getColumnCount(tokens[2]);
                if(expected==0)
                {
                    cout<<"Table Not Found\n";
                    continue;
                }
                db.insert(tokens[2],values);
                cout<<"Record inserted Successfully\n";
            }
            else
            {
                cout<<"Invalid INSERT command\n";
            }
        }
        else if(tokens[0]=="SELECT")
        {
            if(tokens.size()==4 && tokens[1]=="COUNT(*)" && tokens[2]=="FROM")
           {
            db.countSQL(tokens[3]);
           }
           else if(tokens.size()==4 && tokens[2]=="FROM" && tokens[1].find("MAX(")==0)
           {
            string col = tokens[1].substr(4);
            col.pop_back();
            db.maxSQL(tokens[3],col);
           }
           else if(tokens.size()==4 && tokens[2]=="FROM" && tokens[1].find("MIN(")==0)
           {
            string col = tokens[1].substr(4);
            col.pop_back();
            db.minSQL(tokens[3],col);
           }
           else if(tokens.size()==4 && tokens[2]=="FROM" && tokens[1].find("AVG(")==0)
           {
            string col = tokens[1].substr(4);
            col.pop_back();
            db.avgSQL(tokens[3],col);
           }
           else if(tokens.size()==4 && tokens[1]=="*" && tokens[2]=="FROM")
           {
            db.select(tokens[3]);
           }
           else if(tokens.size()==8 && tokens[1]=="*" && tokens[2]=="FROM" && tokens[4]=="WHERE" && tokens[6]=="=")
           {
            db.selectWhere(tokens[3],tokens[5],tokens[7]);
           }
           else if(tokens.size()==7 && tokens[1]=="*" && tokens[2]=="FROM" && tokens[4]=="ORDER" && tokens[5]=="BY")
           {
            db.orderBy(tokens[3],tokens[6]);
           }
           else if(tokens.size()==6 && tokens[1]=="*" && tokens[2]=="FROM" && tokens[4]=="LIMIT")
           {
            db.selectLimit(tokens[3],stoi(tokens[5]));
           }
           else
           {
            cout<<"Invalid SELECT Command\n";
           }
        }
        else if(tokens[0]=="SHOW")
        {
            if(tokens.size()==2 && tokens[1]=="TABLES")
            {
                db.showTables();
            }
            else
            {
                cout<<"Invalid SHOW command\n";
            }
        }
        else if(tokens[0]=="DELETE")
        {
            if(tokens.size()==7 && tokens[1]=="FROM" && tokens[3]=="WHERE" && tokens[5]=="=")
            {
               db.deleteRecord(tokens[2],tokens[6]);
            }
            else
            {
               cout<<"Invalid Delete Command\n";
            }
        }
        else if(tokens[0]=="UPDATE")
        {
            if(tokens.size()==10 && tokens[2]=="SET" && tokens[4]=="=" && tokens[6]=="WHERE" && tokens[8]=="=")
            {
              db.updateRecord(tokens[1],tokens[3],tokens[5],tokens[7],tokens[9]);
            }
            else
            {
                cout<<"Invalid UPDATE command\n";
            }
        }
        else if(tokens[0]=="LOAD")
        {
            if(tokens.size()==2)
            {
                db.loadTable(tokens[1]);
            }
            else
            {
                cout<<"Invalid LOAD Command\n";
            }
        }
        else if(tokens[0]=="COUNT")
        {
            if(tokens.size()==2)
            {
                db.countRecords(tokens[1]);
            }
            else
            {
                cout<<"Invalid COUNT Command\n";
            }
        }
        else if(tokens[0]=="SEARCH")
        {
            if(tokens.size()==3)
            {
                db.searchRecord(tokens[1], tokens[2]);
            }
            else
            {
                cout<<"Invalid SEARCH command\n";
            }
        }
        else if(tokens.size()==4 && tokens[2]=="ORDERBY")
        {
            db.orderBy(tokens[1],tokens[3]);
        } 
        else if(tokens.size()==4 && tokens[2]=="LIMIT")
        {
            db.selectLimit(tokens[1],stoi(tokens[3]));
        }
    }
    return 0;
}