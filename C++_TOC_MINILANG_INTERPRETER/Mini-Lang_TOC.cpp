#include<iostream>
#include<map>
#include<vector>
#include<queue>
#include<stdexcept>
#include<string>
#include<cctype>
using namespace std;
class Variable
{public:
    string datatype;
    int intValue;
    float floatValue;
    double doubleValue;
    string stringValue;
    bool boolValue;};
bool isInteger(string value)
{int state = 0;
 int i = 0;
 if(value.length()==0){return false;}
 if(value[0]=='-' || value[0]=='+')
    {i++;}
 if(i==value.length()){return false;}
 for(; i<value.length(); i++)
    {if(value[i]>='0' && value[i]<='9')
        {state = 1;}
     else
        {return false;}}
 return state==1;}
bool isFloat(string value)
{int state = 0;
 int i = 0;
 if(value.length()==0){return false;}
 if(value[0]=='-' || value[0]=='+')
    {i++;}
 if(i==value.length()){return false;}
 for(; i<value.length(); i++)
    {if(value[i]>='0' && value[i]<='9')
        {if(state==0){state=1;}
         else if(state==2){state=3;}}
     else if(value[i]=='.' && state==1)
        {state=2;}
     else
        {return false;}}
 return state==3;}
bool isIdentifier(string value)
{int state = 0;
 if(value.length()==0){return false;}
 for(int i=0; i<value.length(); i++)
    {char ch = value[i];
     if(state==0)
        {if((ch>='A' && ch<='Z') || (ch>='a' && ch<='z') || ch=='_')
            {state=1;}
         else
            {return false;}}
     else
        {if((ch>='A' && ch<='Z') || (ch>='a' && ch<='z') ||
            (ch>='0' && ch<='9') || ch=='_')
            {state=1;}
         else
            {return false;}}}
 return state==1;}
bool isBoolean(string value)
{return value=="true" || value=="false";}
bool isKeyword(string value)
{if(value=="store" || value=="set" || value=="display" ||
   value=="variable" || value=="print" || value=="delete" ||
   value=="update" || value=="as" || value=="increase" ||
   value=="decrease" || value=="by" || value=="compare" ||
   value=="and" || value=="into" || value=="add" ||
   value=="subtract" || value=="multiply" || value=="divide" ||
   value=="showvars" || value=="countvars" || value=="clearvars" ||
   value=="type" || value=="copy" || value=="help" ||
   value=="about" || value=="exit" || value=="true" ||
   value=="false")
    {return true;}
 return false;}
bool isValidIdentifier(string value)
{return isIdentifier(value) && !isKeyword(value);}
class Lexer
{public:
    vector<string> tokenize(string line)
    {vector<string> tokens;
     string word = "";
     for(int i=0; i<line.length(); i++)
        {if(line[i]=='"')
            {if(word!="")
                {tokens.push_back(word);
                 word="";}
             string value = "\"";
             i++;
             while(i<line.length() && line[i]!='"')
                {value += line[i];
                 i++;}
             if(i==line.length())
                {throw runtime_error("Unterminated String Literal");}
             value += '"';
             tokens.push_back(value);}
         else if(line[i]==' ')
            {if(word!="")
                {tokens.push_back(word);
                 word="";}}
         else if(line[i]=='&')
            {if(word!="")
                {tokens.push_back(word);
                 word="";}
             tokens.push_back("&");}
         else
            {word += line[i];}}
     if(word!="")
        {tokens.push_back(word);}

     for(int i=0; i<tokens.size(); i++)
        {string value = tokens[i];
         if(value=="&" || (value.length()>=2 && value[0]=='"' && value[value.length()-1]=='"'))
            {continue;}
         if(isKeyword(value) || isIdentifier(value) || isInteger(value) || isFloat(value))
            {continue;}
         throw runtime_error("Invalid Token: " + value);}
     return tokens;}};
struct ParseNode
    {string name;
    vector<ParseNode> children;};
class Parser
{private:
    vector<string> tokens;
    int pos;
    ParseNode createNode(string name)
        {ParseNode node;
        node.name = name;
        return node;}
    string current()
        {if(pos>=tokens.size())
        {return "";}
        return tokens[pos];}
    ParseNode take()
        {if(pos>=tokens.size())
            {throw runtime_error("Unexpected End of Command");}
        ParseNode node = createNode(tokens[pos]);
        pos++;
        return node;}
    ParseNode expect(string value)
        {if(current()!=value)
            {throw runtime_error("Expected: " + value);}
        return take();}
    ParseNode expectEither(string a,string b)
        {if(current()!=a && current()!=b)
            {throw runtime_error("Expected: " + a + " or " + b);}
        return take();}
    ParseNode parseIdentifier()
        {if(!isValidIdentifier(current()))
            {throw runtime_error("Invalid Identifier");}
        ParseNode node = createNode("<identifier>");
        node.children.push_back(take());
        return node;}
    ParseNode parseValue()
        {string value = current();
        if(!(isInteger(value) || isFloat(value) ||
             isBoolean(value) || isValidIdentifier(value) ||
             (value.length()>=2 && value[0]=='"' &&
              value[value.length()-1]=='"')))
            {throw runtime_error("Invalid Value");}
        ParseNode node = createNode("<value>");
        node.children.push_back(take());
        return node;}
    ParseNode parseNumber()
        {if(!(isInteger(current()) || isFloat(current())))
            {throw runtime_error("Expected Number");}
        ParseNode node = createNode("<number>");
        node.children.push_back(take());
        return node;}
    ParseNode parseStore()
        {ParseNode node = createNode("<store>");
        node.children.push_back(expectEither("store","set"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("as"));
        node.children.push_back(parseValue());
        return node;}
    ParseNode parseDisplay()
        {ParseNode node = createNode("<display>");
        node.children.push_back(expectEither("display","print"));
        node.children.push_back(expect("variable"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseDelete()
        {ParseNode node = createNode("<delete>");
        node.children.push_back(expect("delete"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseUpdate()
        {ParseNode node = createNode("<update>");
        node.children.push_back(expect("update"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("as"));
        node.children.push_back(parseValue());
        return node;}
    ParseNode parseIncreaseDecrease()
        {ParseNode node = createNode("<increase/decrease>");
        node.children.push_back(expectEither("increase","decrease"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("by"));
        node.children.push_back(parseNumber());
        return node;}
    ParseNode parseCompare()
        {ParseNode node = createNode("<compare>");
        node.children.push_back(expect("compare"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("&"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseCopy()
        {ParseNode node = createNode("<copy>");
        node.children.push_back(expect("copy"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("into"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseArithmetic()
        {ParseNode node = createNode("<arithmetic>");
        ParseNode operation = createNode("<operator>");
        if(current()=="add" || current()=="subtract" ||
           current()=="multiply" || current()=="divide")
            {operation.children.push_back(take());}
        else
            {throw runtime_error("Invalid Arithmetic Operator");}
        node.children.push_back(operation);
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("and"));
        node.children.push_back(parseIdentifier());
        node.children.push_back(expect("into"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseType()
        {ParseNode node = createNode("<type>");
        node.children.push_back(expect("type"));
        node.children.push_back(parseIdentifier());
        return node;}
    ParseNode parseSimpleCommand()
        {ParseNode node = createNode("<simple-command>");
        node.children.push_back(take());
        return node;}
    void printNode(ParseNode node,int level)
        {for(int i=0; i<level; i++)
            {cout<<"   ";}
        cout<<node.name<<endl;
        for(int i=0; i<node.children.size(); i++)
            {printNode(node.children[i],level+1);}}
public:
    ParseNode parse(vector<string>& input)
        {tokens = input;
        pos = 0;
        ParseNode root = createNode("<command>");
        if(current()=="store" || current()=="set")
            {root.children.push_back(parseStore());}
        else if(current()=="display" || current()=="print")
            {root.children.push_back(parseDisplay());}
        else if(current()=="delete")
            {root.children.push_back(parseDelete());}
        else if(current()=="update")
            {root.children.push_back(parseUpdate());}
        else if(current()=="increase" || current()=="decrease")
            {root.children.push_back(parseIncreaseDecrease());}
        else if(current()=="compare")
            {root.children.push_back(parseCompare());}
        else if(current()=="copy")
            {root.children.push_back(parseCopy());}
        else if(current()=="add" || current()=="subtract" ||
                current()=="multiply" || current()=="divide")
            {root.children.push_back(parseArithmetic());}
        else if(current()=="type")
            {root.children.push_back(parseType());}
        else if(current()=="showvars" || current()=="countvars" ||
                current()=="clearvars" || current()=="help" ||
                current()=="about")
            {if(tokens.size()!=1)
            {throw runtime_error("Unexpected Extra Tokens");}
            root.children.push_back(parseSimpleCommand());}
        else
            {throw runtime_error("Unknown Command");}
        if(pos!=tokens.size())
            {throw runtime_error("Unexpected Token: " + current());}
        return root;}
    void printTree(ParseNode root)
    {cout<<endl<<"===== PARSE TREE ====="<<endl;
     printNode(root,0);
     cout<<"======================"<<endl;}};
class Command
{public:
    virtual void execute(map<string,Variable>& variables) = 0;
    virtual ~Command(){}};
class StoreCommand : public Command
{private:
    string variable;
    string value;
public:
    StoreCommand(string v,string val)
    {variable = v;
     value = val;}
    void execute(map<string,Variable>& variables)
    {Variable obj;
     if(value.length()>=2 && value[0]=='"' && value[value.length()-1]=='"')
        {obj.datatype = "string";
         obj.stringValue = value.substr(1,value.length()-2);}
     else if(isInteger(value))
        {obj.datatype = "int";
         obj.intValue = stoi(value);}
     else if(isFloat(value))
        {obj.datatype = "float";
         obj.floatValue = stof(value);}
     else if(isBoolean(value))
        {obj.datatype = "bool";
         obj.boolValue = (value=="true");}
     else
        {obj.datatype = "string";
         obj.stringValue = value;}
     variables[variable] = obj;
     cout<<"[Stored] "<<variable<<endl;}};
class DisplayCommand : public Command
{private:
    string variable;
public:
    DisplayCommand(string v)
    {variable = v;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable obj = variables[variable];
     cout<<variable<<" = ";
     if(obj.datatype=="int"){cout<<obj.intValue;}
     else if(obj.datatype=="float"){cout<<obj.floatValue;}
     else if(obj.datatype=="bool")
        {if(obj.boolValue==true){cout<<"true";}
         else{cout<<"false";}}
     else if(obj.datatype=="string"){cout<<obj.stringValue;}
     cout<<endl;}};
class DeleteCommand : public Command
{private:
    string variable;
public:
    DeleteCommand(string v)
    {variable = v;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     variables.erase(variable);
     cout<<variable<<" Deleted Successfully"<<endl;}};
class UpdateCommand : public Command
{private:
    string variable;
    string newValue;
public:
    UpdateCommand(string v,string val)
    {variable = v;
     newValue = val;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable &obj = variables[variable];
     if(obj.datatype=="int")
        {if(!isInteger(newValue)){throw runtime_error("Datatype Mismatch");}
         obj.intValue = stoi(newValue);}
     else if(obj.datatype=="float")
        {if(!isFloat(newValue) && !isInteger(newValue)){throw runtime_error("Datatype Mismatch");}
         obj.floatValue = stof(newValue);}
     else if(obj.datatype=="bool")
        {if(!isBoolean(newValue)){throw runtime_error("Datatype Mismatch");}
         obj.boolValue = (newValue=="true");}
     else if(obj.datatype=="string")
        {if(newValue.length()>=2 && newValue[0]=='"' && newValue[newValue.length()-1]=='"')
            {obj.stringValue = newValue.substr(1,newValue.length()-2);}
         else{obj.stringValue = newValue;}}
     cout<<variable<<" Updated Successfully"<<endl;}};
class IncreaseCommand : public Command
{private:
    string variable;
    float value;
public:
    IncreaseCommand(string v,float val)
    {variable = v;
     value = val;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable &obj = variables[variable];
     if(obj.datatype=="int")
        {obj.intValue += value;}
     else if(obj.datatype=="float")
        {obj.floatValue += value;}
     else
        {throw runtime_error("Increase Works Only On Numbers");}
     cout<<variable<<" Increased"<<endl;}};
class DecreaseCommand : public Command
{private:
    string variable;
    float value;
public:
    DecreaseCommand(string v,float val)
    {variable = v;
     value = val;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable &obj = variables[variable];
     if(obj.datatype=="int")
        {obj.intValue -= value;}
     else if(obj.datatype=="float")
        {obj.floatValue -= value;}
     else
        {throw runtime_error("Decrease Works Only On Numbers");}
     cout<<variable<<" Decreased"<<endl;}};
class CompareCommand : public Command
{private:
    string a,b;
public:
    CompareCommand(string x,string y)
    {a = x;
     b = y;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(a)==variables.end() || variables.find(b)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable obj1 = variables[a];
     Variable obj2 = variables[b];
     if((obj1.datatype!="int" && obj1.datatype!="float") ||
        (obj2.datatype!="int" && obj2.datatype!="float"))
        {throw runtime_error("Compare Supports Only Numbers");}
     float x,y;
     if(obj1.datatype=="int"){x = obj1.intValue;}
     else{x = obj1.floatValue;}
     if(obj2.datatype=="int"){y = obj2.intValue;}
     else{y = obj2.floatValue;}
     if(x>y){cout<<a<<" > "<<b<<endl;}
     else if(x<y){cout<<a<<" < "<<b<<endl;}
     else{cout<<a<<" == "<<b<<endl;}}};
class ArithmeticCommand : public Command
{private:
    string operation;
    string var1;
    string var2;
    string result;
public:
    ArithmeticCommand(string op,string a,string b,string r)
    {operation = op;
     var1 = a;
     var2 = b;
     result = r;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(var1)==variables.end() || variables.find(var2)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable obj1 = variables[var1];
     Variable obj2 = variables[var2];
     if(obj1.datatype=="string" && obj2.datatype=="string")
        {if(operation!="add"){throw runtime_error("Strings Support Only Add Operation");}
         Variable resultObj;
         resultObj.datatype = "string";
         resultObj.stringValue = obj1.stringValue + obj2.stringValue;
         variables[result] = resultObj;
         cout<<result<<" Stored Successfully"<<endl;
         return;}
     if((obj1.datatype!="int" && obj1.datatype!="float") ||
        (obj2.datatype!="int" && obj2.datatype!="float"))
        {throw runtime_error("Arithmetic Supports Only Numbers");}
     Variable resultObj;
     if(obj1.datatype=="float" || obj2.datatype=="float")
        {float a,b,ans;
         if(obj1.datatype=="int"){a = obj1.intValue;}
         else{a = obj1.floatValue;}
         if(obj2.datatype=="int"){b = obj2.intValue;}
         else{b = obj2.floatValue;}
         if(operation=="add"){ans = a + b;}
         else if(operation=="subtract"){ans = a - b;}
         else if(operation=="multiply"){ans = a * b;}
         else
            {if(b==0){throw runtime_error("Division By Zero");}
             ans = a / b;}
         resultObj.datatype = "float";
         resultObj.floatValue = ans;}
     else
        {int a = obj1.intValue;
         int b = obj2.intValue;
         int ans;
         if(operation=="add"){ans = a + b;}
         else if(operation=="subtract"){ans = a - b;}
         else if(operation=="multiply"){ans = a * b;}
         else
            {if(b==0){throw runtime_error("Division By Zero");}
             resultObj.datatype = "float";
             resultObj.floatValue = (float)a / b;
             variables[result] = resultObj;
             cout<<result<<" Stored Successfully"<<endl;
             return;}
         resultObj.datatype = "int";
         resultObj.intValue = ans;}
     variables[result] = resultObj;
     cout<<result<<" Stored Successfully"<<endl;}};
class ShowVarsCommand : public Command
{public:
    void execute(map<string,Variable>& variables)
    {map<string,Variable>::iterator itr;
     cout<<"\n===== VARIABLES =====\n";
     for(itr=variables.begin(); itr!=variables.end(); itr++)
        {cout<<itr->first<<endl;}
     cout<<"=====================\n";}};
class CountVarsCommand : public Command
{public:
    void execute(map<string,Variable>& variables)
    {cout<<"\nTotal Variables : "<<variables.size()<<endl;}};
class ClearVarsCommand : public Command
{public:
    void execute(map<string,Variable>& variables)
    {variables.clear();
     cout<<"All Variables Deleted Successfully."<<endl;}};
class TypeCommand : public Command
{private:
    string variable;
public:
    TypeCommand(string v)
    {variable=v;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(variable)==variables.end())
        {throw runtime_error("Variable Not Found");}
     Variable obj=variables[variable];
     cout<<"\nVariable : "<<variable<<endl;
     cout<<"Datatype : ";
     if(obj.datatype=="int"){cout<<"Integer";}
     else if(obj.datatype=="float"){cout<<"Float";}
     else if(obj.datatype=="bool"){cout<<"Boolean";}
     else{cout<<"String";}
     cout<<endl;}};
class CopyCommand : public Command
{private:
    string source;
    string destination;
public:
    CopyCommand(string s,string d)
    {source=s;
     destination=d;}
    void execute(map<string,Variable>& variables)
    {if(variables.find(source)==variables.end())
        {throw runtime_error("Variable Not Found");}
     variables[destination]=variables[source];
     cout<<endl<<"Variable Copied Successfully."<<endl;}};
class Interpreter
{private:
    map<string,Variable> variables;
    queue<Command*> commandQueue;
    Lexer lexer;
    Parser parser;
public:
    void parse(string line)
    {vector<string> tokens;
     try
        {tokens = lexer.tokenize(line);}
     catch(exception& e)
        {cout<<"Lexical Error : "<<e.what()<<endl;
         return;}
     if(tokens.size()==0){return;}
     ParseNode tree;
     try
        {tree = parser.parse(tokens);}
     catch(exception &e)
        {cout<<"Syntax Error : "<<e.what()<<endl;
         return;}
     parser.printTree(tree);
     if((tokens[0]=="store" || tokens[0]=="set") && tokens.size()==4)
        {commandQueue.push(new StoreCommand(tokens[1],tokens[3]));}
     else if((tokens[0]=="display" || tokens[0]=="print") && tokens.size()==3)
        {commandQueue.push(new DisplayCommand(tokens[2]));}
     else if(tokens[0]=="delete" && tokens.size()==2)
        {commandQueue.push(new DeleteCommand(tokens[1]));}
     else if(tokens[0]=="update" && tokens.size()==4)
        {commandQueue.push(new UpdateCommand(tokens[1],tokens[3]));}
     else if(tokens[0]=="increase" && tokens.size()==4)
        {commandQueue.push(new IncreaseCommand(tokens[1],stof(tokens[3])));}
     else if(tokens[0]=="decrease" && tokens.size()==4)
        {commandQueue.push(new DecreaseCommand(tokens[1],stof(tokens[3])));}
     else if(tokens[0]=="compare" && tokens.size()==4)
        {commandQueue.push(new CompareCommand(tokens[1],tokens[3]));}
     else if(tokens[0]=="showvars")
        {commandQueue.push(new ShowVarsCommand());}
     else if(tokens[0]=="countvars")
        {commandQueue.push(new CountVarsCommand());}
     else if(tokens[0]=="clearvars")
        {commandQueue.push(new ClearVarsCommand());}
     else if(tokens[0]=="type" && tokens.size()==2)
        {commandQueue.push(new TypeCommand(tokens[1]));}
     else if(tokens[0]=="copy" && tokens.size()==4)
        {commandQueue.push(new CopyCommand(tokens[1],tokens[3]));}
     else if(tokens.size()==6)
        {commandQueue.push(new ArithmeticCommand(tokens[0],tokens[1],tokens[3],tokens[5]));}
     else if(tokens[0]=="help")
        {cout<<endl<<"================= AVAILABLE COMMANDS ================="<<endl;
         cout<<"store <variable> as <value>"<<endl;
         cout<<"display variable <variable>"<<endl;
         cout<<"update <variable> as <value>"<<endl;
         cout<<"delete <variable>"<<endl;
         cout<<"showvars"<<endl;
         cout<<"countvars"<<endl;
         cout<<"clearvars"<<endl;
         cout<<"type <variable>"<<endl;
         cout<<"copy <source> into <destination>"<<endl;
         cout<<"add <var1> and <var2> into <result>"<<endl;
         cout<<"subtract <var1> and <var2> into <result>"<<endl;
         cout<<"multiply <var1> and <var2> into <result>"<<endl;
         cout<<"divide <var1> and <var2> into <result>"<<endl;
         cout<<"increase <variable> by <number>"<<endl;
         cout<<"decrease <variable> by <number>"<<endl;
         cout<<"compare <var1> & <var2>"<<endl;
         cout<<"analyze <token>"<<endl;
         cout<<"pda <parentheses_string>"<<endl;
         cout<<"about"<<endl;
         cout<<"help"<<endl;
         cout<<"exit"<<endl;
         cout<<"======================================================"<<endl;}
     else if(tokens[0]=="about")
        {cout<<endl<<"========================================="<<endl;
         cout<<"MiniLang Interpreter"<<endl;
         cout<<"Version : 3.0.0"<<endl;
         cout<<"Language : C++"<<endl;
         cout<<"Project Type : DFA, CFG and PDA Based Interpreter"<<endl;
         cout<<"TOC Concepts : DFA, Regular Languages, CFG, PDA"<<endl;
         cout<<"========================================="<<endl;}}
    //DFA State Transition Demonstration
    void analyzeToken(string value)
    {cout<<"\n===== DFA TOKEN ANALYSIS ====="<<endl;
     cout<<"Input : "<<value<<endl;
     if(isIdentifier(value))
        {cout<<"DFA : Identifier"<<endl;
         cout<<"q0 --letter/underscore--> q1"<<endl;
         cout<<"q1 --letter/digit/underscore--> q1"<<endl;
         cout<<"Final State : q1 (ACCEPTED)"<<endl;}
     else if(isInteger(value))
        {cout<<"DFA : Integer"<<endl;
         cout<<"q0 --digit--> q1"<<endl;
         cout<<"q1 --digit--> q1"<<endl;
         cout<<"Final State : q1 (ACCEPTED)"<<endl;}
     else if(isFloat(value))
        {cout<<"DFA : Float"<<endl;
         cout<<"q0 --digit--> q1"<<endl;
         cout<<"q1 --decimal point--> q2"<<endl;
         cout<<"q2 --digit--> q3"<<endl;
         cout<<"q3 --digit--> q3"<<endl;
         cout<<"Final State : q3 (ACCEPTED)"<<endl;}
     else if(isBoolean(value))
        {cout<<"DFA : Boolean Literal"<<endl;
         cout<<"Final State : ACCEPTED"<<endl;}
     else
        {cout<<"Final State : REJECTED"<<endl;}
     cout<<"==============================\n";}
    void demonstratePDA(string input)
    {vector<char> st;
     bool accepted = true;
     cout<<"\n===== PDA DEMONSTRATION ====="<<endl;
        if(input=="")
            {cout<<"Input : EPSILON"<<endl;}
        else
            {cout<<"Input : "<<input<<endl;}
        cout<<"Initial Stack : EMPTY"<<endl;
        for(int i=0; i<input.length(); i++)
            {char ch = input[i];
                if(ch=='(')
                    {st.push_back('(');
                     cout<<"\nReading '(' -> PUSH"<<endl;}
                else if(ch==')')
                    {if(st.empty())
                            {cout<<"\nReading ')' -> POP NOT POSSIBLE"<<endl;
                             accepted = false;
                             break;}
                        st.pop_back();
                        cout<<"\nReading ')' -> POP"<<endl;}
                else if((ch>='a' && ch<='z') ||(ch>='A' && ch<='Z'))
                    {cout<<"\nReading '"<<ch<<"' -> IGNORE"<<endl;}
                else{cout<<"\nInvalid Input Symbol : "<<ch<<endl;
                     accepted = false;
                     break;}
                cout<<"Stack : ";
                if(st.empty())
                    {cout<<"EMPTY";}
                else
                    {for(int j=0; j<st.size(); j++)
                            {cout<<st[j];}}
                cout<<endl;}
        if(!st.empty())
            {accepted = false;}
        cout<<"\nFinal State : ";
        if(accepted)
            {cout<<"ACCEPTED"<<endl;}
        else
            {cout<<"REJECTED"<<endl;}
        cout<<"Final Stack : ";
        if(st.empty())
            {cout<<"EMPTY";}
        else
            {for(int i=0; i<st.size(); i++)
                    {cout<<st[i];}}
        cout<<"\n=============================\n";}
    //Executing Command
    void executeCommands()
    {while(!commandQueue.empty())
        {Command *command = commandQueue.front();
         commandQueue.pop();
         try
            {command->execute(variables);}
         catch(exception& e)
            {cout<<"Error : "<<e.what()<<endl;}
         delete command;}}
    void analyze(string value)
    {analyzeToken(value);}
    bool isAnalyzeCommand(string line)
    {vector<string> tokens;
     try{tokens = lexer.tokenize(line);}
     catch(exception& e){return false;}
     if(tokens.size()==2 && tokens[0]=="analyze")
        {analyzeToken(tokens[1]);
         return true;}
     return false;}};
int main()
    {Interpreter interpreter;
     string line;
     cout<<"  ===================================="<<endl;
     cout<<"       MINILANG INTERPRETER 3.0"<<endl;
     cout<<"  ===================================="<<endl;
     cout<<"DFA Based Lexical Analysis + CFG Based Syntax Analysis"<<endl;
     cout<<"Type help to see available commands."<<endl;
     while(true)
        {cout<<"--> ";
         getline(cin,line);
         if(line=="exit" || line=="exit interpreter")
            {break;}
         if(line.length()>=8 && line.substr(0,8)=="analyze ")
            {interpreter.analyze(line.substr(8));
             continue;}
         if(line=="pda")
            {interpreter.demonstratePDA("");
             continue;}
         if(line.length()>=4 && line.substr(0,4)=="pda ")
            {interpreter.demonstratePDA(line.substr(4));
             continue;}
         interpreter.parse(line);
         interpreter.executeCommands();}
     cout<<"\n===================================================="<<endl;
     cout<<" Thank you for using MiniLang Interpreter"<<endl;
     cout<<" Version : 3.0.0"<<endl;
     cout<<" Interpreter Closed Successfully"<<endl;
     cout<<"===================================================="<<endl;
     return 0;}
