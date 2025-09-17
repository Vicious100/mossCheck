/*****************************************************************************
Title: Two Pass Assembler
Author: Astitva Pandey
Roll Number: 2201CS20
Declaration of Authorship
This cpp file, asm.cpp, is part of the assignment of CS210 at the 
department of Computer Science and Engg, IIT Patna . 
*****************************************************************************/
#include <bits/stdc++.h>
using namespace std;

vector<pair<int, string>> errors;//To store errors along with respective line numbers 
vector<int> SETOperation;//for SET
vector<string> allInstructions; //To read and store all the lines from the test files
vector<pair<int, int>> invalidOperand; //to store not number operand value
set<string> extras;
vector<pair<string, string>> resultantCodes;// to store the 8 nibble code
map<string, pair<int, int>> OPR;//for storing mnemonics and their operand type
map<int, string> OperatorMap, OperandMap, LabelMap, originalOperands;//different maps for operator,operand,label
map<string, bool> nextLine;//to store whether label is without opcode or not
map<string, int> labelLineMatching;//mapping label to corresponding line number
vector<pair<int, int>> notANumber;
bool additionalOperands = false;
int PC = 0;//initializing Program counter
string CurrentOpcode, CurrentOperand, CurrentLabel;//for storing current operand,opcodeand label
bool HaltCheck = false, loopChecker = false;//for detecting halt and infinite loop


//declarstion of functions
void store(string my_line, int currentLine);
void printListing(string filename);
void readFile(string filename);
bool chkSpace(char c);
void printWarning(string filename,bool isHalt,bool isInfiniteLoop);
void printError(string filename);
void print_binary(string filename);

void initialize() //initializing the operation map
{
    // key-> instruction    value->{opcode,operand} 
    // data->opcode=-1
    // SET->opcode=-2
    // 0-> no operand
    // 1-> value
    // 2-> offset
    vector<string> key={"data","SET","ldc","adc","ldl","stl","ldnl","stnl","add","sub","shl","shr","adj","a2sp","sp2a","call","return","brz","brlz","br","HALT"};
    vector<pair<int,int>> value={{-1,1},{-2,1},{0,1},{1,1},{2,2},{3,2},{4,2},{5,2},{6,0},{7,0},{8,0},{9,0},{10,1},{11,0},{12,0},{13,2},{14,0},{15,2},{16,2},{17,2},{18,0}};
    for(int i=0;i<key.size();i++){
        OPR[key[i]]=value[i];
    }
}

//check functions

bool chkSpace(char c){
	if(c==' '){
    	return 1;
    }
    return 0;
}
string::iterator clearSpace(string &temp){
    return remove_if(temp.begin(), temp.end(), chkSpace);
}
bool validForStoll(string s){
    if(s.size()==0){
        return 0;
    }
    if(s[0]>='0' && s[0]<='9'){
        return 1;
    }
    if(s[0]=='-' || s[0]=='+') return 1;
    return 0;
}
long long Stoll(string s){
    return 0ll;
}
bool isValidHexCharacter(char c){
    bool ret;
    if((c>='0' && c<='9') || (c>='A' && c<='F') || (c>='a' && c<='f')){
        ret=true;
    }
    else{
        ret=false;
    }
    return ret;
}
int k=1;
bool isValidHex(string s){
    bool ret=true;
    int n=s.size();
    for(int i=0;i<n;i++){
        if(!isValidHexCharacter(s[i])){
            ret=false;
            break;
        }
    }
    return ret;
}
bool isValidOctCharacter(char c){
    bool ret;
    if(c>='0' && c<='7'){
        ret=true;
    }
    else{
        ret=false;
    }
    return ret;
}
bool isValidOct(string s){
    bool ret=true;
    int n=s.size();
    for(int i=0;i<n;i++){
        if(!isValidOctCharacter(s[i])){
            ret=false;
            break;
        }
    }
    return ret;
}
bool isValidDecCharacter(char c){
    bool ret;
    if(c>='0' && c<='9'){
        ret=true;
    }
    else{
        ret=false;
    }
    return ret;
}
bool isValidDecimal(string s){
    bool ret=true;
    int n=s.size();
    for(int i=0;i<n;i++){
        if(!isValidDecCharacter(s[i])){
            ret=false;
            break;
        }
    }
    return ret;
}
bool isValidBinCharacter(char c){
    bool ret;
    if(c>='0' && c<='1'){
        ret=true;
    }
    else{
        ret=false;
    }
    return ret;
}
bool isValidBinary(string s){
    bool ret=true;
    int n=s.size();
    for(int i=0;i<n;i++){
        if(!isValidBinCharacter(s[i])){
            ret=false;
            break;
        }
    }
    return ret;
}
bool checkInteger(string inputString)
{
    int n=inputString.size();
    char temp[n];
    for (int i = 0; i < n; i++){
        temp[i] = inputString[i];
    }
    if(validForStoll(inputString) && k==0){
        return 0;
    }
    long long l=Stoll(inputString);
    l = strtol(temp, NULL, 0); // converting string to integer
    if (inputString != "0" && l == 0)
        return false; // strol gives 0 for "ajsj"
    return true;
}
signed main()
{
    cout << "Enter the filename:" << endl;
    string filename;
    cin >> filename;
    readFile(filename);
    initialize();
    // for(auto i:allInstructions){
    //     cout<<i<<endl;
    // }
    int currentLine = 1;
    //first pass-> takes line by line code and seperate label, opcode and operand and look for errors
    for (int i = 0; i < allInstructions.size(); i++)//line by line process of code
    {
        auto currLine = allInstructions[i];
        additionalOperands = 0;
        CurrentOpcode = "";
        CurrentOperand = "";
        CurrentLabel = "";

        store(currLine, currentLine);
        // cout << "ME" << endl;
        if(CurrentLabel==""){
            bool flag=1;
            int n=allInstructions.size();
            for(int i=0;i<n;i++){
                flag&=isValidHex(allInstructions[i]);
            }
        }
        else{
            LabelMap[PC] = CurrentLabel;
            extras.insert(CurrentLabel);
            labelLineMatching[CurrentLabel] = PC;//setting label value as PC
            if (CurrentOpcode == "")// checking if label is followed by opcode or not
            {
                nextLine[CurrentLabel] = 1;
            }
            else
            {
                nextLine[CurrentLabel] = 0;
            }
        }
        if (CurrentOpcode != "")
        {
            if (CurrentOpcode == "SET" || CurrentOpcode == "data")//handling SET and data separately
            {
                SETOperation.push_back(PC);
            }
            OperatorMap[PC] = CurrentOpcode;
            OperandMap[PC] = CurrentOperand;
            originalOperands[PC] = CurrentOperand;
            PC++;//incresing PC only when opcode is present
        }
        currentLine++;
    }

    for (auto i : notANumber)
    {
        string temp_oper = OperandMap[i.first];
        if (find(extras.begin(), extras.end(), temp_oper) != extras.end())
        {
            OperandMap[i.first] = to_string(labelLineMatching[temp_oper] - i.first - 1);//for jump statements storing label value as PC+1-Pc(label)
        }
        else
        {
            errors.push_back({currentLine, "no such label exists"});//error handling
        }
    }
    if (errors.size() == 0)
    {
        int n=SETOperation.size();
        int m=invalidOperand.size();
        for (int i=0;i<n;i++)
        {
            if (OperatorMap[SETOperation[i]] == "SET")//for jump statements storing label value as PC+1-Pc(label)
            {
                labelLineMatching[LabelMap[SETOperation[i]]] = stoi(OperandMap[SETOperation[i]]);
            }
        }
        for (int j=0;j<m;j++)
        {
            string temp_oper = OperandMap[invalidOperand[j].first];
            if (labelLineMatching.find(temp_oper) == labelLineMatching.end())
            {
                errors.push_back({currentLine, "not a number"});
                continue;
            }
            else{
            }
        }
    }
    //second pass-> prints the listing file and machine-readable file and check for errors
    if (errors.size() == 0)//if no errors print the listing file and binary file
    {
        cout << "Writing the listing and binary file" << endl;
        printListing(filename);
        print_binary(filename);
    }
    else //if errors print log file
    {
        cout << "Writing the log file !!" << endl;
        printError(filename);
    }
    return 0;
}
void store(string myLine, int currentLine)//to separate labels,operands and opcodes
{
    auto endOfLine = find(myLine.begin(), myLine.end(), ';'); // reads till ;
    int n=endOfLine-myLine.begin();
    int i=0;
    // seperating label,operand and mnemonic
    if (find(myLine.begin(), myLine.end(), ':') != myLine.end())
    {
        for (i; myLine[i] != ':'; i++)
        {
            if (myLine[i] != ' ')
            {
                CurrentLabel += myLine[i];
            }
        }
        i++;
    }
    while (i != n && myLine[i] == ' ')
        i++;
    while (i != n && myLine[i] != ' ')
    {
        CurrentOpcode += myLine[i];
        i++;
    }
    while (i != n && myLine[i] == ' ')
        i++;
    while (i != n && myLine[i] != ' ')
    {
        CurrentOperand += myLine[i];
        i++;
    }
    while (i != n && myLine[i] == ' ')
        i++;
    if (i != n)
    {
        additionalOperands = 1;//checking for extra operand
    }
    // error handling

    if (CurrentLabel != "" && CurrentLabel[0] >= '0' && CurrentLabel[0] <= '9')//label name should not start with number
    {
        errors.push_back({currentLine, "invalid label detected"});//3abc
    }
    else if (CurrentLabel != "" && extras.find(CurrentLabel) != extras.end())//same label name is detected twice
    {
        errors.push_back({currentLine, "Duplicate label definition"});
    }
    if (CurrentOpcode != "" && OPR.find(CurrentOpcode) == OPR.end())
    {
        // cout<<currentLine<<" "<<CurrentOpcode<<endl;
        errors.push_back({currentLine, "invalid mnemonic detected"});//abc 2
    }
    else if (CurrentOpcode != "")
    {
        if (additionalOperands){
            notANumber.push_back({PC, currentLine});
        }
        if (OPR[CurrentOpcode].second == 2)
        {
            if (CurrentOperand == "")
            {
                errors.push_back({currentLine, "missing operand"}); //sub 2
            }
            else if (!checkInteger(CurrentOperand))
            {
                if (CurrentOperand[0] < '0' || CurrentOperand[0] > '9')
                {
                    notANumber.push_back({PC, currentLine});
                }
                else
                {
                    errors.push_back({currentLine, "invalid label name"});
                }
            }
        }
        if (OPR[CurrentOpcode].second == 1)
        {
            if (!checkInteger(CurrentOperand) && (CurrentOpcode == "SET" || CurrentOpcode == "data")) //handling non numeric operand for SET and data
            {
                errors.push_back({currentLine, "not a number"});
            }
            if (CurrentOperand == "")
            {
                errors.push_back({currentLine, "Missing operand"});
            }
            else if (!checkInteger(CurrentOperand))
            {
                invalidOperand.push_back({PC, currentLine});
            }
        }
        if (OPR[CurrentOpcode].second == 0)
        {
            if (CurrentOperand != "")
            {
                errors.push_back({currentLine, "Unexpected operand"});
            }
        }
        
    }
}
void readFile(string filename)
{
    ifstream myfile;
    myfile.open(filename);
    while (myfile){
        string content;
        getline(myfile, content);
        auto temp = content;
        auto ending=clearSpace(temp);
        temp.erase(ending, temp.end());
        if (!temp.size()){
            continue;
        }
        else{
            allInstructions.push_back(content);
        }
    }
}
void printWarning(string filename,bool isHalt,bool isInfiniteLoop){
    if(!isHalt && !isInfiniteLoop) return;
    string temp="";
    for(int j=0;j<filename.size();j++){
        temp+=filename[j];
        if(filename[j]=='.'){
            break;
        }
    }
    string extension="log";
    temp+=extension;
    ofstream logFile;
    logFile.open(temp);
    if(isHalt){
        logFile << "Waring : HALT is missing !!" << endl;
    }
    if(isInfiniteLoop){
        logFile << "Warning : Infinite loop detected !!" << endl;
    }
}
void printListing(string filename)
{
    string temp="";
    for(int j=0;j<filename.size();j++){
        temp+=filename[j];
        if(filename[j]=='.'){
            break;
        }
    }
    string extension="l";
    temp+=extension;
    ofstream listingStream;
    listingStream.open(temp);

    for (int i = 0; i < PC; i++)
    {
        stringstream s,ss, s1;
        string extras1,currentOpcode,CurrentOperand,hexCounter,startingZeros;
        char operation[100];
        for (int j = 0; j < 100; j++)
            operation[j] = '?';
        extras1 = LabelMap[i];
        currentOpcode = OperatorMap[i];
        CurrentOperand = OperandMap[i];
        if (extras1 == originalOperands[i] && extras1 != "")
            loopChecker = 1;//handling infinit loop-> label: ldc label
        s << hex << i;
        hexCounter = s.str();//converting counter to hexadecimal
        for (int i = 0; i < 8 - hexCounter.length(); i++)
        {
            startingZeros.push_back('0');
        }
        auto temp = startingZeros;
        temp += hexCounter;
        hexCounter = temp;//to put leading zeroes
        if (currentOpcode == "HALT")
            HaltCheck = 1;// checking whether halt is present or not


        if (currentOpcode != "SET" && currentOpcode != "data")
        {
            int ops = OPR[currentOpcode].first;
            ss << hex << ops;
        }
        auto it = CurrentOperand.begin();
        for (int j = 0; j < CurrentOperand.size(); j++)
        {
            operation[j] = CurrentOperand[j];
        }

        if (checkInteger(CurrentOperand))
        {
            int val = strtol(operation, NULL, 0);
            s1 << hex << val;
        }
        else
        {
            int val = labelLineMatching[CurrentOperand];
            s1 << hex << val;// for converting opcodes and operand to hexadecimal 
        }

        string decoderVal = "";
        if (currentOpcode == "SET" || currentOpcode == "data")
        {
            decoderVal += s1.str();
        }
        else
        {
            string htp = s1.str();
            int len = s1.str().length();
            int len1 = ss.str().length();
            if (len > 6)//handling for negative numbers..removing the first two most significant bits
            {
                htp = s1.str().substr(len - 6, 6);
            }
            if (len1 == 2)
            {
                decoderVal += (htp + ss.str());
            }
            else
            {
                decoderVal += (htp + "0" + ss.str());
            }
        }
        startingZeros = "";
        for (int i = 0; i < 8 - decoderVal.length(); i++)
        {
            startingZeros.push_back('0');
        }
        temp = startingZeros;
        temp += decoderVal;
        decoderVal = temp;

        if (nextLine[extras1]==0)
        {
            if (extras1 == "")
            {
                listingStream << hexCounter << " ";
                listingStream << decoderVal << " ";
                listingStream << currentOpcode << " " ;
                listingStream << originalOperands[i] << endl;
            }
            else
            {
                listingStream << hexCounter+" " ;
                listingStream<< decoderVal + " " ;
                listingStream<< extras1 + ": " ;
                listingStream<< currentOpcode << " "; 
                listingStream<< originalOperands[i] << endl;
            }
        }
        else
        {
            listingStream << hexCounter + "          " ;
            listingStream << extras1 + ":" << endl;
            listingStream << hexCounter + " " ;
            listingStream << decoderVal + " " ;
            listingStream << currentOpcode + " " ;
            listingStream << originalOperands[i] << endl;
        }
        resultantCodes.push_back({decoderVal, currentOpcode});//storing codes and mnemonic
    }
    printWarning(filename,HaltCheck,loopChecker);//creating log file for warning
}

void printError(string filename)//for printing errors
{
    sort(errors.begin(), errors.end());
    string temp="";
    for(int j=0;j<filename.size();j++){
        temp+=filename[j];
        if(filename[j]=='.'){
            break;
        }
    }
    string extension="log";
    temp+=extension;
    ofstream errorLog;
    errorLog.open(temp);
    for (int i = 0; i < errors.size(); i++)
    {
        errorLog << "Error on line " << errors[i].first << " : " << errors[i].second << endl;
    }
}

void print_binary(string filename)
{
    string temp="";
    for(int j=0;j<filename.size();j++){
        temp+=filename[j];
        if(filename[j]=='.'){
            break;
        }
    }
    string extension="o";
    temp+=extension;
    ofstream binStream;
    binStream.open(temp, ios::binary);

    for (int i = 0; i < resultantCodes.size(); i++)
    {
        unsigned int x = stoul(resultantCodes[i].first, nullptr, 16);//converting hex to decimal
        string result = bitset<32>(x).to_string();//Using bitset<32>(x).to_string() to get the binary

        //adding two check bits for SET and data
        if (resultantCodes[i].second == "SET")//10->SET
        {
            result.push_back('1');
            result.push_back('0');
        }
        else if (resultantCodes[i].second == "data")//01->data
        {
            result.push_back('0');
            result.push_back('1');
        }
        else//00->no set/data
        {
            result.push_back('0');
            result.push_back('0');
        }
        for (char j:result)//writing in the binary file
        {
            binStream.write((char *)&j, sizeof(j));
        }//for each instruction writing a 34 bit binary number 
    }
}