/*****************************************************************************
Title: Emulator
Author: Astitva Pandey
Roll Number: 2201CS20
Declaration of Authorship
This cpp file, emu.cpp, is part of the assignment of CS210 at the 
department of Computer Science and Engg, IIT Patna . 
*****************************************************************************/


#include<bits/stdc++.h>
using namespace std;
string code;
vector<pair<int,int>> operations;//{operand,opcode}
vector<vector<int>> traceFile;
int A,B,PC,SP;//reg1,reg2,Program counter,Stack Pointer
bool endProgram=0;
int memory[1<<24];//memory
vector<int> MemoryLocations;//stores the memory location that has been accesssed
int k=1;
string filename;
void readBin(){
    ifstream input;
    input.open(filename,ios::binary);
    char x;
    int counter=0;
    int pc=0;
    while(true){
        if(!(input.read((char*)&x,sizeof(x)))){
            break;
        }
        counter++;
        code.push_back(x);
        if(counter==34){//8 nibble code = code for set/data
            string operand,opcode,checkIfSet;//for operand,opcode,checkSet in binary
            for(int i=0;i<24;i++){
                if(i<24){
                    operand.push_back(code[i]);
                }
            }
            for(int i=24;i<32;i++){
                if(i>23 && i<32){
                    opcode.push_back(code[i]);
                }
            }
            checkIfSet+=code[32];
            checkIfSet+=code[33];
            code.clear();
            if(checkIfSet=="00"){
                if(operand[0]=='1'){// if number in negative
                    int j=0;
                    code.clear();
                    string newOperand;
                    int k=24;
                    while(k--){
                        newOperand.push_back(' ');
                    }
                    for(char i:operand){
                        if(i=='1'){
                            newOperand[j++]='0';
                        }
                        else{
                            newOperand[j++]='1';
                        }
                    }
                    code.clear();
                    operand=newOperand;
                    operations.push_back({-1*(stoi(operand,0,2)+1),stoi(opcode,0,2)});//2's complement
                }
                else{
                    code.clear();
                    operations.push_back({stoi(operand,0,2),stoi(opcode,0,2)});
                }
            }
            else{//if set/data is present
                MemoryLocations.push_back(pc);
                operand.append(opcode);
                code.clear();
                if(operand[0]=='1'){// if number in negative
                    code.clear();
                    int j=0;
                    string newOperand;
                    int k=24;
                    while(k--){
                        newOperand.push_back(' ');
                    }
                    for(char i:operand){
                        if(i=='1'){
                            newOperand[j++]='0';
                        }
                        else{
                            newOperand[j++]='1';
                        }
                        code.clear();
                    }
                    operand=newOperand;
                    if(checkIfSet[0]=='0' && checkIfSet[1]=='1'){
                        memory[pc]=-1*stoi(operand,0,2);
                        code.clear();
                    }
                    operations.push_back({-1*(stoi(operand,0,2)+1),stoi(opcode,0,2)});//2's complement
                }
                else{
                    operations.push_back({stoi(operand,0,2),stoi(opcode,0,2)});
                    if(checkIfSet[0]=='0' && checkIfSet[1]=='1'){
                        memory[pc]=stoi(operand,0,2);//setting memory for data mnemonic
                    }
                }
            }
            pc++;
            counter=0;
        }
    }
}
void runCode(){
    while(PC<operations.size() && !endProgram){//while PC doesnt end or HALT doesn't come
        // cout<<"ME"<<endl;
        int currentOperand=operations[PC].first;
        int currentOpcode=operations[PC].second;
        int temp=PC;
        if(currentOpcode==0){//ldc function
            function<void()> ldc=[&](){
                B=A;
                A=currentOperand;
            };
            ldc();
        }
        else if(currentOpcode==1){//adc function
            function<void()> adc=[&](){
                A+=currentOperand;
            };
            adc();
        }
        else if(currentOpcode==2){//ldl function
            function<void()> ldl=[&](){
                B=A;
                A=memory[SP+currentOperand];
            };
            ldl();
        }
        else if(currentOpcode==3){//stl function
            function<void()> stl=[&](){
                memory[SP+currentOperand]=A;
                MemoryLocations.push_back(SP+currentOperand);
                A=B;
            };
            stl();
        }
        else if(currentOpcode==4){//ldnl function
            function<void()> ldnl=[&](){
                A=memory[A+currentOperand];
            };
            ldnl();
        }
        else if(currentOpcode==5){//stnl function
            function<void()> stnl=[&](){
                memory[A+currentOperand]=B;
                MemoryLocations.push_back(A+currentOperand);
            };
            stnl();
        }
        else if(currentOpcode==6){//add function
            function<void()> add=[&](){
                A+=B;
            };
            add();
        }
        else if(currentOpcode==7){//sub function
            function<void()> sub=[&](){
                A=B-A;
            };
            sub();
        }
        else if(currentOpcode==8){//shl function
            function<void()> shl=[&](){
                A=B<<A;
            };
            shl();
        }
        else if(currentOpcode==9){//shr function
            function<void()> shr=[&](){
                A=B>>A;
            };
            shr();
        }
        else if(currentOpcode==10){//adj function
            function<void()> adj=[&](){
                SP+=currentOperand;
            };
            adj();
        }
        else if(currentOpcode==11){//a2sp
            function<void()> a2sp=[&](){
                SP=A;
                A=B;
            };
            a2sp();
        }
        else if(currentOpcode==12){//sp2a
            function<void()> sp2a=[&](){
                B=A;
                A=SP;
            };
            sp2a();
        }
        else if(currentOpcode==13){//call
            function<void()> call=[&](){
                B=A;
                A=PC;
                PC=PC+currentOperand;
            };
            call();
        }
        else if(currentOpcode==14){//ret
            function<void()> ret=[&](){
                PC=A;
                A=B;
            };
            ret();
        }
        else if(currentOpcode==15){//brz
            function<void()> brz=[&](){
                if(A==0){
                    PC+=currentOperand;
                }
            };
            brz();
        }
        else if(currentOpcode==16){//brlz
            function<void()> brlz=[&](){
                if(A<0){
                    PC+=currentOperand;
                }
            };
            brlz();
        }
        else if(currentOpcode==17){//br
            function<void()> br=[&](){
                PC+=currentOperand;
            };
            br();
        }
        else if(currentOpcode==18){//HALT
            function<void()> HALT=[&](){
                endProgram=true;
            };
            HALT();
            break;
        }

        vector<int> currentTrace={A,B,PC,SP};
        traceFile.push_back(currentTrace);
        PC++;
    }
}


signed main(){
    cout<<"Enter the file name : "<<endl;
    cin>>filename;
    readBin();//read the binary file to get opcodes and operands
    runCode();
    
    if(!endProgram){//handling no HALT warning
        cout<<"Warning: No Halt Detected,program exited due to end of file\n\n";
    }
    while(k==1){
        cout<<"To see the trace line by line: type 1\nTo see current Memory Dump: type2\nTo exit loop: Type 3"<<endl;
        int option;
        cin>>option;
        if(option==1){
            cout<<"Creating Trace file \n";
            string::iterator dotLocation=find(filename.begin(),filename.end(),'.');
            int eraseIndex=distance(filename.begin(),dotLocation)+1;
            filename.erase(eraseIndex);
            filename+="trace";
            ofstream writeFile;
            writeFile.open(filename);
            int ind=0;
            for(vector<int> line:traceFile){
                writeFile<<"Line = "<<(++ind)<<" A = "<<line[0]<<" B = "<<line[1]<<" PC = "<<line[2]<<" SP = "<<line[3]<<"\n";
            }
            continue;
        }
        if(option==2){
            cout<<"Creating memory Dump file \n";
            //prints only the memory that has been accessed
            string::iterator dotLocation=find(filename.begin(),filename.end(),'.');
            int eraseIndex=distance(filename.begin(),dotLocation)+1;
            filename.erase(eraseIndex);
            filename+="memdump";
            ofstream writeFile;
            writeFile.open(filename);

            for(int i=0;i<MemoryLocations.size();i++){
                //converting memory location and value to hexadecimal
                stringstream a,b;
                a<<hex<<MemoryLocations[i];
                b<<hex<<memory[MemoryLocations[i]];
                string position=a.str(),currentValue=b.str();
                string startUnset="";
                for(int i=0;i<8-position.length();i++){
                    startUnset.push_back('0');
                }
                position=startUnset+position;
                startUnset.clear();
                for(int i=0;i<8-currentValue.length();i++){
                    startUnset.push_back('0');
                }
                currentValue=startUnset+currentValue;
                writeFile<<position<<" "<<currentValue<<"\n";
            }
            continue;
        }
        if(option==3){
            break;
        }
        cout<<"Invalid command"<<endl;
        continue;
    }
    return 0;
}